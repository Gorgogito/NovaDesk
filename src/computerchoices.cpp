#include "computerchoices.h"
#include "language.h"
#include "parts.h"
#include "viewer.h"
#include <QApplication>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QScreen>
#include <QSettings>

namespace nova {
using namespace parts;
namespace {
const QList<int> rates{120,90,60,30,15},heights{2160,1440,1080,720,540},speeds{100,50,25,10,5};
int oneOf(const QList<int> &list,int value) {return list.contains(value)?value:0;}
// One without a key is known by its name alone, as in the list of computers.
QString entry(const Saved::Device &device) {
    if (device.key.size()==32) return ComputerChoices::group+QString::fromLatin1(device.key.left(12).toHex());
    if (device.name.isEmpty()) return {};
    return ComputerChoices::group+"n"+QString::fromLatin1(QCryptographicHash::hash(device.name.toLower().toUtf8(),QCryptographicHash::Sha256).left(12).toHex());
}
}
QJsonObject ComputerChoices::json() const {
    QJsonObject o;
    if (!screen.isEmpty()) o["screen"]=screen;
    if (full) o["full"]=true;
    if (muted) o["muted"]=true;
    if (fps) o["fps"]=fps;
    if (height) o["height"]=height;
    if (mbps) o["mbps"]=mbps;
    return o;
}
ComputerChoices ComputerChoices::from(const QJsonObject &o) {
    ComputerChoices c;
    c.screen=o["screen"].toString().left(128);c.full=o["full"].toBool();c.muted=o["muted"].toBool();
    c.fps=oneOf(rates,o["fps"].toInt());c.height=oneOf(heights,o["height"].toInt());c.mbps=oneOf(speeds,o["mbps"].toInt());
    return c;
}
ComputerChoices ComputerChoices::of(const Saved::Device &device) {
    const auto key=entry(device);
    return key.isEmpty()?ComputerChoices():from(QJsonDocument::fromJson(QSettings().value(key).toString().toUtf8()).object());
}
bool ComputerChoices::save(const Saved::Device &device) const {
    const auto key=entry(device);
    if (key.isEmpty()) return false;
    QSettings prefs;
    if (*this==ComputerChoices()) prefs.remove(key);
    else prefs.setValue(key,QString::fromUtf8(QJsonDocument(json()).toJson(QJsonDocument::Compact)));
    prefs.sync();
    return prefs.status()==QSettings::NoError;
}
ComputerChoicesDialog::ComputerChoicesDialog(const Saved::Device &device,QWidget *parent):QDialog(parent),before(ComputerChoices::of(device)) {
    const auto name=Saved::nameOf(device);
    setObjectName("computerChoices");setWindowTitle(tr("Preferences for %1").arg(name));setAttribute(Qt::WA_DeleteOnClose);
    setMinimumWidth(qMin(ui::dp(570),760));
    auto *outer=column(this,22,14);
    outer->addWidget(new Elided(windowTitle(),"title"));
    auto *content=new QWidget;auto *v=column(content,0,14);v->setContentsMargins(0,0,10,0);
    outer->addWidget(scrolling(content),1);
    v->addWidget(label(tr("They count each time you connect to this computer from here. The others open as usual."),"note"));
    auto pick=[&](const char *id,const QString &title,const QString &hint) {
        auto *box=new ui::Combo;box->setObjectName(id);box->setAccessibleName(title);ui::fix(box,190,40);
        v->addWidget(option(title,hint,box));
        return box;
    };
    auto limits=[](QComboBox *box,const QList<int> &values,const QString &text,int now) {
        box->addItem(tr("As usual"),0);
        for (int n:values) box->addItem(text.arg(n),n);
        box->setCurrentIndex(qMax(0,box->findData(now)));
    };
    screen=pick("choiceScreen",tr("Open windows on"),tr("The screen here where this computer appears."));
    screen->addItem(tr("As usual"),QString());
    const auto screens=QApplication::screens();
    for (int i=0;i<screens.size();++i) screen->addItem(Viewer::screenLabel(screens[i],i+1),screens[i]->name());
    // One that is not connected now keeps its place.
    if (!before.screen.isEmpty() && screen->findData(before.screen)<0) screen->addItem(tr("%1 (not connected)").arg(before.screen),before.screen);
    screen->setCurrentIndex(qMax(0,screen->findData(before.screen)));
    full=new ui::Switch({});full->setObjectName("choiceFull");full->setChecked(before.full);
    v->addWidget(option(tr("Open in full screen"),tr("Several screens fill one monitor each, where there are enough."),full));
    muted=new ui::Switch({});muted->setObjectName("choiceMuted");muted->setChecked(before.muted);
    v->addWidget(option(tr("Start without sound"),tr("You can turn it on during the session."),muted));
    v->addWidget(line());
    height=pick("choiceHeight",tr("Largest picture"),tr("A smaller one uses less data. The screen there stays the same."));
    limits(height,heights,"%1p",before.height);
    fps=pick("choiceRate",tr("Pictures per second, at most"),tr("Less uses less data and is easier on both computers."));
    limits(fps,rates,tr("%1 fps"),before.fps);
    mbps=pick("choiceSpeed",tr("Speed limit for each screen"),tr("For slow or expensive connections."));
    limits(mbps,speeds,"%1 Mbps",before.mbps);
    v->addWidget(label(tr("The other computer's own limits always count. The largest picture and the speed limit need this version there too."),"note"));
    auto *actions=row(outer);
    auto *usual=button(tr("As usual"));usual->setAccessibleName(tr("Set everything back to usual"));usual->setAutoDefault(false);actions->addWidget(usual);
    connect(usual,&QPushButton::clicked,this,[this]{
        for (auto *box:{screen,fps,height,mbps}) box->setCurrentIndex(0);
        for (auto *box:{full,muted}) box->setChecked(false);
    });
    actions->addStretch();
    auto *cancel=button(tr("Cancel"));cancel->setAutoDefault(false);actions->addWidget(cancel);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    auto *save=button(tr("Save"),"primary");save->setDefault(true);actions->addWidget(save);
    auto *problem=label(tr("Could not save this. Try again."),"error");problem->hide();outer->addWidget(problem);
    connect(save,&QPushButton::clicked,this,[this,device,problem]{
        if (chosen()==before || chosen().save(device)) return accept();
        problem->show();
    });
    fitDialog(this,content);
}
ComputerChoices ComputerChoicesDialog::chosen() const {
    return {screen->currentData().toString(),full->isChecked(),muted->isChecked(),
            fps->currentData().toInt(),height->currentData().toInt(),mbps->currentData().toInt()};
}
}
