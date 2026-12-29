#include "settingsbackup.h"
#include "computerchoices.h"
#include "design.h"
#include "language.h"
#include "managed.h"
#include "sshhosts.h"
#include "team.h"
#include "workspace.h"
#include "deviceid.h"
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSettings>

namespace nova::SettingsBackup {
namespace {
struct Entry {
    enum Kind { Switch, Number, Text } kind;
    int low=0,high=0;      // Of a number. For a text, `high` is the longest.
    QStringList choices;   // If the text is one of a few.
};
// Left out on purpose: whatever lets others in or changes Windows, such as SSH
// for allowed devices, the start with Windows and the ID with its password.
const QMap<QString,Entry> &known() {
    static const QMap<QString,Entry> list=[]{
        QMap<QString,Entry> l;
        for (const char *name:{"darkMode","followSystem","highContrast","reopenSessions","keepAwake","askWhereToSave","echoCancellation",
            "fittingScreens","hdrColor","matchColors","holdMouse","instantTyping","pointerCrossing","useGamepads","touchKeys","sshOptionIsMeta",
            "indexRecordings","saveActivity","shareControl","publicRelays","menu/history","menu/recordings","menu/ssh","menu/teams"})
            l.insert(name,{Entry::Switch});
        const auto number=[&](const char *name,int low,int high){l.insert(name,{Entry::Number,low,high});};
        number("textSize",80,200);number("mode",0,3);number("rate",0,3);number("mbps",5,500);number("resolution",0,4320);
        number("resumeSeconds",0,3600);number("keyboardProfile",0,2);number("systemKeys",0,2);number("sshFontSize",8,40);number("recordingDays",0,3650);
        const auto text=[&](const char *name,int longest,const QStringList &choices={}){l.insert(name,{Entry::Text,0,longest,choices});};
        text("darkTheme",32,ui::themes());text("lightTheme",32,ui::themes());text("language",16);
        text("touchMode",16,{"direct","trackpad"});text("openSessionsOn",128);text("sshFont",128);
        return l;
    }();
    return list;
}
// The value in the kind it should have, or an invalid one.
QVariant checked(const Entry &e,const QJsonValue &v) {
    switch (e.kind) {
    case Entry::Switch: return v.isBool()?QVariant(v.toBool()):QVariant();
    case Entry::Number: {
        const double n=v.toDouble(-1);
        return v.isDouble() && n==int(n) && n>=e.low && n<=e.high?QVariant(int(n)):QVariant();
    }
    case Entry::Text: {
        const auto s=v.toString();
        const bool fits=v.isString() && !s.isEmpty() && s.size()<=e.high && (e.choices.isEmpty() || e.choices.contains(s));
        return fits?QVariant(s):QVariant();
    }
    }
    return {};
}
QJsonArray rows(const char *key) {return QJsonDocument::fromJson(QSettings().value(key).toByteArray()).array();}
bool store(const char *key,const QJsonArray &list) {
    QSettings prefs;prefs.setValue(key,QJsonDocument(list).toJson(QJsonDocument::Compact));prefs.sync();
    return prefs.status()==QSettings::NoError;
}
// Variables can hold passwords, and the other two mean something on one computer only.
std::optional<SshHost> plain(const QJsonObject &o) {
    auto h=SshHost::from(o);
    h.environment.clear();h.agentSocket.clear();h.device.clear();h.source=SshHost::Source::Saved;
    if (h.id.isEmpty() || h.id.size()>64 || h.id.contains(':') || !h.valid()) return {};
    return h;
}
std::optional<QJsonObject> computer(const QJsonObject &o) {
    static const QRegularExpression mac("^([A-F0-9]{12})?$");
    const auto text=[&](const char *key,int longest){return o[key].toString().trimmed().left(longest);};
    const QJsonObject c{{"name",text("name",48)},{"group",text("group",48)},{"mac",text("mac",12)},{"host",text("host",259)},{"deviceId",text("deviceId",32)}};
    if (c["name"].toString().isEmpty() || !mac.match(c["mac"].toString()).hasMatch()) return {};
    if (const auto host=c["host"].toString();!host.isEmpty() && !Workspace::validTarget(host)) return {};
    if (const auto id=c["deviceId"].toString();!id.isEmpty() && !DeviceId::valid(id)) return {};
    return c;
}
QJsonObject children(const QString &group) {
    QSettings prefs;prefs.beginGroup(group.chopped(1));
    QJsonObject all;
    for (const auto &key:prefs.childKeys()) all[key]=prefs.value(key).toString();
    return all;
}
// The start of a public key, or of the hash of a name.
bool validKey(const QString &key) {
    static const QRegularExpression form("^n?[0-9a-f]{24}$");
    return form.match(key).hasMatch();
}
constexpr char kind[]="NovaDesk settings";
const QString nameGroup="computerNames/";
constexpr int most=200;
}
int Content::count() const {
    int n=int(hosts.size()+computers.size()+names.size()+choices.size());
    for (const auto &v:settings) if (!v.isNull()) ++n;
    return n;
}
QByteArray write() {
    const QSettings prefs;
    QJsonObject settings;
    for (auto it=known().begin();it!=known().end();++it) {
        QJsonValue v;
        if (prefs.contains(it.key())) {
            const auto now=prefs.value(it.key());
            v=it->kind==Entry::Switch?QJsonValue(now.toBool()):it->kind==Entry::Number?QJsonValue(now.toInt()):QJsonValue(now.toString());
            if (!checked(*it,v).isValid()) v=QJsonValue();
        }
        settings[it.key()]=v;
    }
    QJsonArray hosts,computers;
    for (const auto &row:rows("sshHosts")) if (const auto h=plain(row.toObject())) hosts.append(h->json());
    for (const auto &row:rows("computers")) if (const auto c=computer(row.toObject())) computers.append(*c);
    QJsonObject choices;
    const auto kept=children(ComputerChoices::group);
    for (auto it=kept.begin();it!=kept.end();++it)
        choices[it.key()]=ComputerChoices::from(QJsonDocument::fromJson(it->toString().toUtf8()).object()).json();
    return QJsonDocument(QJsonObject{{"kind",kind},{"version",1},{"made",QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
        {"settings",settings},{"sshHosts",hosts},{"computers",computers},{"computerNames",children(nameGroup)},{"computerChoices",choices}}).toJson();
}
std::optional<Content> read(const QByteArray &file,QString *why) {
    const auto o=QJsonDocument::fromJson(file).object();
    if (file.size()>maxSize || o["kind"].toString()!=kind || !o["settings"].isObject()) {
        *why=tr("This is not a file with settings of NovaDesk.");return {};
    }
    if (o["version"].toInt()!=1) {*why=tr("A later version made this file. Update NovaDesk here first.");return {};}
    Content c;
    c.made=QDateTime::fromString(o["made"].toString(),Qt::ISODate);
    const auto settings=o["settings"].toObject();
    for (auto it=settings.begin();it!=settings.end();++it) {
        const auto e=known().find(it.key());
        if (e!=known().end() && (it->isNull() || checked(*e,*it).isValid())) c.settings[it.key()]=*it;
    }
    for (const auto &row:o["sshHosts"].toArray()) if (const auto h=plain(row.toObject());h && c.hosts.size()<most) c.hosts.append(h->json());
    for (const auto &row:o["computers"].toArray()) if (const auto x=computer(row.toObject());x && c.computers.size()<most) c.computers.append(*x);
    const auto names=o["computerNames"].toObject(),choices=o["computerChoices"].toObject();
    for (auto it=names.begin();it!=names.end() && c.names.size()<most;++it) if (validKey(it.key()) && !it->toString().trimmed().isEmpty())
        c.names[it.key()]=it->toString().simplified().left(64);
    for (auto it=choices.begin();it!=choices.end() && c.choices.size()<most;++it) if (validKey(it.key()))
        if (const auto one=ComputerChoices::from(it->toObject());one!=ComputerChoices()) c.choices[it.key()]=one.json();
    return c;
}
bool apply(const Content &c) {
    QSettings prefs;
    for (auto it=c.settings.begin();it!=c.settings.end();++it) {
        const auto e=known().find(it.key());
        if (e==known().end() || Managed::locked(it.key())) continue;
        if (it->isNull()) prefs.remove(it.key());
        else if (const auto v=checked(*e,*it);v.isValid()) prefs.setValue(it.key(),v);
    }
    for (auto it=c.names.begin();it!=c.names.end();++it) prefs.setValue(nameGroup+it.key(),it->toString());
    for (auto it=c.choices.begin();it!=c.choices.end();++it)
        prefs.setValue(ComputerChoices::group+it.key(),QString::fromUtf8(QJsonDocument(it->toObject()).toJson(QJsonDocument::Compact)));
    prefs.sync();
    bool ok=prefs.status()==QSettings::NoError;
    // An entry that is here already stays as it is.
    auto merge=[&ok](const char *key,const QJsonArray &more,auto same) {
        auto list=rows(key);const auto before=list.size();
        for (const auto &row:more) if (std::none_of(list.begin(),list.end(),[&](const QJsonValue &old){return same(old.toObject(),row.toObject());})) list.append(row);
        if (list.size()!=before) ok=store(key,list) && ok;
    };
    merge("sshHosts",c.hosts,[](const QJsonObject &a,const QJsonObject &b){return a["id"]==b["id"];});
    merge("computers",c.computers,[](const QJsonObject &a,const QJsonObject &b){return a["name"]==b["name"] && a["host"]==b["host"] && a["mac"]==b["mac"];});
    return ok;
}
}
