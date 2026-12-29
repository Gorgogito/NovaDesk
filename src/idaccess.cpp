#include "idaccess.h"
#include "code.h"
#include "home.h"
#include "language.h"
#include "log.h"
#include "managed.h"
#include "parts.h"
#include "saveddevices.h"
#include "secretstore.h"
#include "sharedinput.h"
#include "team.h"
#include "workspace.h"
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QLineEdit>
#include <QSet>
#include <QSettings>
#include <QSpinBox>
#include <QTimer>

namespace nova {
using namespace parts;
namespace IdAccess {
namespace {
const QString hostEntry("idaccess/host");
QString entry(const QString &id) {return "idaccess/to/"+id;}
QVariantList known() {return QSettings().value("idaccess/known").toList();}
void setKnown(const QVariantList &rows) {QSettings().setValue("idaccess/known",rows);}
QByteArray load(const QString &account) {
    const auto item=Secrets::load(account);
    return item.state==Secrets::State::Found && item.value.size()==64?item.value:QByteArray();
}
// A third of a second, during which a window need not do anything else.
QByteArray derive(const QString &id,const QString &password) {
    QApplication::setOverrideCursor(Qt::WaitCursor);
    auto secret=Code::secret(id,password);
    QApplication::restoreOverrideCursor();
    return secret;
}
QLineEdit *secretField(const QString &name) {
    auto *field=new QLineEdit;field->setEchoMode(QLineEdit::Password);field->setAccessibleName(name);
    field->setMaxLength(128);ui::fix(field,0,42);
    return field;
}
QString noMemory() {return tr("This did not work. It needs 128 MB of free memory. Close something and try again.");}
}
Host host() {
    QSettings prefs;
    Host h;
    h.id=prefs.value("idaccess/id").toString();
    if (!Code::lasting(h.id)) h.id.clear();
    h.on=!h.id.isEmpty() && prefs.value("idaccess/on",false).toBool();
    h.control=prefs.value("idaccess/control",false).toBool();
    return h;
}
QByteArray hostSecret() {return host().on?load(hostEntry):QByteArray();}
bool turnOn(const QString &id,const QByteArray &secret,bool control) {
    if (!Code::lasting(id) || secret.size()!=64 || !Secrets::save(hostEntry,secret)) return false;
    QSettings prefs;
    prefs.setValue("idaccess/id",id);prefs.setValue("idaccess/control",control);prefs.setValue("idaccess/on",true);
    prefs.sync();
    return prefs.status()==QSettings::NoError;
}
bool turnOff() {
    QSettings prefs;
    prefs.setValue("idaccess/on",false);prefs.sync();
    const bool gone=Secrets::remove(hostEntry);
    return gone && prefs.status()==QSettings::NoError;
}
QString weakness(const QString &password) {
    if (password.size()<8) return tr("Use at least 8 characters.");
    bool other=false;
    QSet<QChar> kinds;
    for (const auto c:password) {kinds.insert(c);other=other || !c.isDigit();}
    if (!other) return tr("Use letters too, not only digits.");
    if (kinds.size()<5) return tr("Use more different characters.");
    return {};
}
QString idOf(const QString &name) {
    for (const auto &row:known()) if (const auto map=row.toMap();map["name"]==name && Code::lasting(map["id"].toString())) return map["id"].toString();
    return {};
}
QByteArray remembered(const QString &id) {return load(entry(id));}
void remember(const QString &id,const QString &name,const QByteArray &secret) {
    auto rows=known();
    rows.removeIf([&](const QVariant &row){return row.toMap()["id"]==id || row.toMap()["name"]==name;});
    rows.prepend(QVariantMap{{"id",id},{"name",name}});
    while (rows.size()>32) Secrets::remove(entry(rows.takeLast().toMap()["id"].toString()));
    setKnown(rows);
    if (secret.isEmpty()) Secrets::remove(entry(id));
    else if (!Secrets::save(entry(id),secret)) qCWarning(lcAccess)<<"Could not remember the password of a computer, so it is asked for next time.";
}
void forget(const QString &id) {
    if (id.isEmpty()) return;
    auto rows=known();
    rows.removeIf([&](const QVariant &row){return row.toMap()["id"]==id;});
    setKnown(rows);Secrets::remove(entry(id));
}

// Text that wraps needs more height than a dialog asks for by itself.
static void fit(QDialog *dialog) {
    auto *layout=dialog->layout();
    layout->invalidate();
    const int width=qMax(dialog->minimumWidth(),layout->totalMinimumSize().width());
    dialog->setMinimumHeight(layout->totalHeightForWidth(width));
    dialog->resize(qMax(width,dialog->isVisible()?dialog->width():0),dialog->minimumHeight());
}
Setup::Setup(QWidget *parent):QDialog(parent) {
    const auto now=host();
    id=now.id.isEmpty()?Code::createLasting():now.id;
    setObjectName("idAccess");setWindowTitle(tr("Connect with ID and password"));setAttribute(Qt::WA_DeleteOnClose);
    setMinimumWidth(ui::dp(460));
    auto *v=column(this,22,12);
    v->addWidget(label(tr("Connect with ID and password"),"title"));
    v->addWidget(label(tr("Whoever knows both can connect anytime, and nobody here has to choose Allow. Share them only with people you trust completely."),"note"));
    auto *box=frame("well");auto *r=horizontal(box,12);r->setContentsMargins(14,10,10,10);
    auto *words=column(nullptr,0,2);r->addLayout(words,1);
    words->addWidget(label(tr("ID of this computer"),"subtle"));
    auto *number=label(Code::grouped(id),"heading");number->setObjectName("ownId");number->setFont(ui::figures(number->font()));
    number->setTextInteractionFlags(Qt::TextSelectableByMouse|Qt::TextSelectableByKeyboard);words->addWidget(number);
    auto *copy=button(tr("Copy"));copy->setAccessibleName(tr("Copy the ID"));r->addWidget(copy);
    copy->setAutoDefault(false);
    connect(copy,&QPushButton::clicked,this,[this]{qApp->clipboard()->setText(Code::grouped(id));});
    v->addWidget(box);
    password=secretField(tr("Password"));password->setObjectName("idPassword");
    again=secretField(tr("Repeat the password"));again->setObjectName("idPasswordAgain");
    if (now.on) password->setPlaceholderText(tr("Leave empty to keep the current one"));
    setting(v,now.on?tr("New password"):tr("Password"),password);
    setting(v,tr("Repeat the password"),again);
    v->addWidget(label(tr("At least 8 characters, and not one you use elsewhere."),"note"));
    auto *choice=new Segments(tr("They can"),{tr("Use this computer"),tr("Only watch")},
        {tr("They see all screens, use the mouse and keyboard, hear sound and copy files."),tr("They see all screens and cannot change anything.")});
    ui::fix(choice,0,46);choice->setCurrent(now.on && !now.control?1:0);level=choice->group;
    v->addWidget(label(tr("They can"),"field"));v->addWidget(choice);
    v->addWidget(label(tr("It works while %1 is open here, also in the background, and someone is signed in with the screen unlocked.").arg(QCoreApplication::applicationName()),"note"));
    problem=label("","error");problem->setObjectName("idProblem");problem->hide();v->addWidget(problem);
    auto *actions=row(v);
    if (now.on) {
        auto *off=button(tr("Turn off"));off->setObjectName("idOff");off->setAutoDefault(false);actions->addWidget(off);
        connect(off,&QPushButton::clicked,this,[this]{
            if (turnOff()) return accept();
            problem->setText(tr("Could not change this. Try again."));problem->show();fit(this);
        });
    }
    actions->addStretch();
    auto *cancel=button(tr("Cancel"));cancel->setAutoDefault(false);actions->addWidget(cancel);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    auto *done=button(now.on?tr("Save"):tr("Turn on"),"primary");done->setDefault(true);actions->addWidget(done);
    done->setProperty("role","save");
    connect(done,&QPushButton::clicked,this,&Setup::save);
    password->setFocus();fit(this);
}
void Setup::save() {
    const auto fail=[this](const QString &why,QWidget *at){problem->setText(why);problem->show();fit(this);at->setFocus();ui::announce(problem,why);};
    const auto now=host();
    const auto text=password->text();
    const bool control=level->checkedId()==0;
    auto secret=now.on && text.isEmpty() && again->text().isEmpty()?hostSecret():QByteArray();
    if (secret.isEmpty()) {
        if (const auto why=weakness(text);!why.isEmpty()) return fail(why,password);
        if (text!=again->text()) return fail(tr("The two passwords are different."),again);
        secret=derive(id,text);
        if (secret.isEmpty()) return fail(noMemory(),password);
    }
    if (!turnOn(id,secret,control)) return fail(tr("Could not change this. Try again."),password);
    accept();
}
Ask::Ask(const QString &id,const QString &name,QWidget *parent):QDialog(parent) {
    setObjectName("askPassword");setWindowTitle(tr("Password"));setAttribute(Qt::WA_DeleteOnClose);
    setMinimumWidth(ui::dp(400));
    auto *v=column(this,22,12);
    v->addWidget(label(name.isEmpty()?tr("Password of the other computer"):tr("Password of %1").arg(name),"title"));
    v->addWidget(label(tr("ID %1. The password was chosen there, under Settings, Access.").arg(Code::grouped(id)),"note"));
    auto *field=secretField(tr("Password"));field->setObjectName("idPassword");v->addWidget(field);
    store=new QCheckBox(tr("Remember it on this computer"));store->setObjectName("rememberPassword");v->addWidget(store);
    auto *problem=label("","error");problem->hide();v->addWidget(problem);
    auto *actions=row(v);actions->addStretch();
    auto *cancel=button(tr("Cancel"));cancel->setAutoDefault(false);actions->addWidget(cancel);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    auto *go=button(tr("Connect"),"primary");go->setDefault(true);go->setEnabled(false);actions->addWidget(go);
    connect(field,&QLineEdit::textChanged,go,[go](const QString &text){go->setEnabled(!text.isEmpty());});
    connect(go,&QPushButton::clicked,this,[=,this]{
        secret=derive(id,field->text());
        if (!secret.isEmpty()) return accept();
        problem->setText(noMemory());problem->show();fit(this);
    });
    field->setFocus();fit(this);
}
bool Ask::keep() const {return store->isChecked();}
}

// Host: keep answering the ID of this computer while that is allowed. Busy or
// not, as a visitor is told when someone else is here.
void Home::tendIdAccess() {
    const auto relays=relayAccess();
    const bool wanted=IdAccess::host().on && !team->signedIn() && !team->managed() &&
        !Managed::denied("savedAccess") && !Managed::denied("personal");
    if (!wanted) {idDesk.reset();return;}
    if (idDesk && idRelays==relays) return;
    idDesk.reset();
    const auto secret=IdAccess::hostSecret();
    if (secret.isEmpty()) {
        qCWarning(lcAccess)<<"The secret for access with ID and password cannot be read, so nobody can use it.";
        return showNotice(tr("Access with ID and password is unavailable. Set the password again under Settings, Access."));
    }
    idRelays=relays;
    idDesk=std::make_unique<CodeDesk>(secret,relays);
    connect(idDesk.get(),&CodeDesk::visited,this,&Home::admitById);
    connect(idDesk.get(),&CodeDesk::failed,this,[this]{
        idDesk.release()->deleteLater();
        QTimer::singleShot(60000,this,&Home::tendIdAccess);
    });
}
void Home::openIdAccess() {
    auto *dialog=new IdAccess::Setup(this);
    connect(dialog,&QDialog::accepted,this,[this]{
        const bool on=IdAccess::host().on;
        Workspace::log(on?"Turned on access with ID and password":"Turned off access with ID and password",{});
        idDesk.reset();tendIdAccess();refreshDevices();
        showNotice(on?tr("This computer can now be reached with its ID and password."):tr("Access with ID and password is off."),true);
    });
    dialog->open();
}
// Host: a visitor has proved ID and password and waits for an invitation.
void Home::admitById() {
    const auto refuse=[this]{
        if (!idDesk) return;
        idDesk->offer(IdAccess::engaged);
        // Those who are waiting have it by then. Later ones may be luckier.
        QTimer::singleShot(3000,idDesk.get(),[this,desk=idDesk.get()]{if (!byId) desk->withdraw();});
    };
    const auto free=[this]{
        return idDesk && IdAccess::host().on && !busy() && sessions.isEmpty() && !team->signedIn() && !team->managed() &&
            !QApplication::activeModalWidget() && !QApplication::activePopupWidget();
    };
    if (!free() || admitting) {
        // Several may prove it at once. The first one's invitation is on its way.
        if (byId && link && !sharing) return;
        qCInfo(lcAccess)<<"Turned away a visitor with the password because a session, a dialog or a workspace is in the way.";
        return refuse();
    }
    const auto admit=[this,free](Config shown){
        if (!free()) return false;
        const auto grant=IdAccess::host();
        Config cfg;cfg.screens=shown.screens;
        if (!cfg.supportedDisplays() && cfg.screens.size()>1) cfg.screens.resize(1);
        if (!cfg.supportedDisplays()) return false;
        cfg.mode=Mode(modes->checkedId());cfg.fps=rates->currentData().toInt();
        cfg.mbps=mbps->value();cfg.resolution=resolutions->currentData().toInt();
        cfg.control=cfg.audio=grant.control;
        cfg.options=Managed::shareDefaults();
        cfg.options.tools=grant.control?cfg.options.tools|Files:0;
        cfg.options.invitationSeconds=60;
        Managed::enforce(cfg.options);
        cfg.automaticNetwork=true;cfg.relays=relayAccess();
        QString why;
        if (!requestPermissions(cfg.control,why)) {showNotice(why);return false;}
        online=true;
        setup(Role::Host);
        byId=true;shareRequest=cfg;pendingDisplays=cfg.screens;
        status(tr("Someone connects with ID and password"),tr("They know the password of this computer."));
        access->setText(describeShare(cfg));
        QMetaObject::invokeMethod(link,[l=link,cfg]{
            l->allowPairing([](bool local){
                return Saved::publicKey(Saved::seed(local?Saved::Identity::LocalHost:Saved::Identity::InternetHost,true));
            });
            l->hostInternet(cfg);
        });
        return true;
    };
    Config cfg;
    for (const auto &d:displays()) if (!d.portal) cfg.screens.append(d);
    if (cfg.screens.isEmpty()) {
        // Such as with the lid closed. Any display will do.
        Saved::Device anyone;anyone.control=true;anyone.displays={"any"};
        return admitWithoutDisplays(anyone,std::make_shared<std::atomic_bool>(false),admit,refuse);
    }
    if (!admit(cfg)) refuse();
}
// Viewer: a permanent ID. Asks for the password unless it is remembered.
void Home::joinById(const QString &id,bool ask) {
    if (busy()) return;
    if (const auto secret=IdAccess::remembered(id);!ask && !secret.isEmpty()) return lookForId(id,secret,true);
    QString name;
    for (const auto &d:Saved::devices(false)) if (IdAccess::idOf(d.name)==id) name=d.name;
    auto *dialog=new IdAccess::Ask(id,name,this);
    connect(dialog,&QDialog::accepted,this,[this,dialog,id]{if (!busy()) lookForId(id,dialog->secret,dialog->keep());});
    dialog->open();
}
void Home::lookForId(const QString &id,const QByteArray &secret,bool keep) {
    const auto again=[this,id,secret,keep]{lookForId(id,secret,keep);};
    lastAttempt=again;
    lookFor([secret](CodeSearch &s,RelayAccess relays){s.start(secret,relays);},[=,this](const QString &invitation){
        if (invitation==IdAccess::engaged) {
            leaveSession();
            showNotice(tr("The password is right, but that computer is busy. Someone is connected to it, or a question is open there."));
            return offerRemedy(tr("Try again"),again);
        }
        joinInvitation(invitation);
        if (!link) return leaveSession();
        byId=true;
        connect(link,&Link::hostSaved,this,[this,id,secret,keep](const QByteArray &info){
            const auto device=Saved::fromHost(info);
            if (device.name.isEmpty()) return;
            IdAccess::remember(id,device.name,keep?secret:QByteArray());
            refreshDevices();
        });
    },[=,this](int problem){
        field->setText(Code::grouped(id));
        // Without the internet, a wrong password looks the same as nobody there.
        if (CodeSearch::Problem(problem)==CodeSearch::Problem::Offline) return codeFailed(problem);
        qCInfo(lcApp)<<"No computer answered to an ID and its password.";
        showNotice(tr("No computer answers to this ID and password. Check both, and that %1 is open there.").arg(QCoreApplication::applicationName()));
        offerRemedy(tr("Type the password again"),[this,id]{joinById(id,true);});
    });
}
}
