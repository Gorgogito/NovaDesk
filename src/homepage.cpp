// The first page: connect with a code, share with a code, and the computers
// that already let this one in.
#include "home.h"
#include "language.h"
#include "brandinfo.h"
#include "code.h"
#include "computers.h"
#include "computerchoices.h"
#include "deviceid.h"
#include "idaccess.h"
#include "wake.h"
#include "log.h"
#include "parts.h"
#include "secretstore.h"
#include "sshhosts.h"
#include "team.h"
#include "viewingsession.h"
#include "workspace.h"
#include <QApplication>
#include <QClipboard>
#include <QInputDialog>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QTimer>

namespace nova {
using namespace parts;
namespace {
const QString product=QString::fromUtf8(brand::name);
QString connectNote() {return tr("Type the code it shows.");}
}
QWidget *Home::connectPage() {
    auto *page=new QWidget;auto *v=column(page,0,18);rooms.append(v);
    banner=new ui::Landscape(nullptr,true);ui::fix(banner,0,124);
    auto *greeting=column(banner,0,5);greeting->setContentsMargins(26,0,26,0);
    greeting->addStretch();
    greeting->addWidget(label(tr("Your computers, from anywhere"),"bannerTitle"));
    auto *promise=label(tr("Connect with a short code. Nobody gets in unless you allow it."),"bannerText");
    greeting->addWidget(promise);greeting->addStretch();
    v->addWidget(banner);

    sessionCard=frame("card");
    auto *now=horizontal(sessionCard,12);now->setContentsMargins(18,12,12,12);
    now->addWidget(tile(Icon::MonitorPair,36,20));now->addWidget(label(tr("You are connected"),"rowTitle"),1);
    sessionList=button(tr("Open windows"),"soft");sessionList->setObjectName("activeSessions");
    auto *list=new QMenu(sessionList);sessionList->setMenu(list);
    connect(list,&QMenu::aboutToShow,this,[this,list]{list->clear();populateSessions(list,nullptr);});
    now->addWidget(sessionList);sessionCard->hide();v->addWidget(sessionCard);

    computersArea=new QWidget;auto *mine=column(computersArea,0,10);
    auto *head=row(mine);head->addWidget(label(tr("Your computers"),"heading"),1);
    auto *all=button("","link");
    connect(all,&QPushButton::clicked,this,[this]{openLibrary(Library::Computers);});
    head->addWidget(all);
    computers=new ComputerGrid(1);mine->addWidget(computers);
    connect(computers,&ComputerGrid::arranged,all,[this,all]{
        all->setText(computers->hiddenCount()?tr("See all %1").arg(computers->count()):tr("Manage"));
        all->setAccessibleName(computers->hiddenCount()?tr("See all your computers"):tr("Manage your computers"));
    });
    computersArea->hide();v->addWidget(computersArea);

    auto *both=horizontal(nullptr,16);v->addLayout(both);homeColumns=both;
    // Use another computer.
    connectCard=frame("card");both->addWidget(connectCard,1);
    auto *c=column(connectCard,20,0);cardLayouts.append(c);
    auto *title=row(c,12);title->addWidget(tile(Icon::Connect),0,Qt::AlignTop);
    auto *words=column(nullptr,0,2);title->addLayout(words,1);
    words->addWidget(new Elided(tr("Connect to a computer"),"heading"));
    connectHint=label(connectNote(),"note");words->addWidget(connectHint);
    c->addSpacing(16);
    inviteLabel=label(tr("Code from the other computer"),"field");c->addWidget(inviteLabel);c->addSpacing(7);
    inputBox=frame("input");inputBox->setProperty("large",true);ui::fix(inputBox,0,50);
    auto *input=horizontal(inputBox,9);input->setContentsMargins(14,0,7,0);
    field=new QLineEdit;field->setObjectName("embedded");field->setAccessibleName(tr("Code from the other computer"));
    field->setAccessibleDescription(tr("Twelve digits. An invitation link works too."));
    inviteLabel->setBuddy(field);
    field->setMaxLength(256);field->setPlaceholderText("0000 0000 0000");field->setMinimumWidth(40);
    field->setFont(ui::figures(field->font()));
    field->setInputMethodHints(Qt::ImhPreferNumbers|Qt::ImhNoPredictiveText);field->installEventFilter(this);
    input->addWidget(field,1);
    paste=action(tr("Paste"),Icon::Clipboard,"paste");paste->setToolTip(tr("Paste a code or an invitation link"));
    input->addWidget(paste);c->addWidget(inputBox);
    error=label("","error");error->hide();c->addWidget(error);
    c->addStretch();c->addSpacing(16);
    go=primary(tr("Connect"));c->addWidget(go);
    connect(field,&QLineEdit::textEdited,this,&Home::shapeCode);
    connect(field,&QLineEdit::textChanged,this,[this](const QString &s){
        setError({});showNotice({});
        if (!team->signedIn() && !team->managed()) {
            const auto digits=Code::digits(s);
            const auto parsed=DeviceId::verify(s.trimmed());
            if (Code::lasting(digits)) connectHint->setText(tr("The permanent ID of a computer. Choose Connect, then type its password."));
            else if (Code::valid(digits)) connectHint->setText(tr("That is a complete code. Choose Connect."));
            else if (const auto trouble=Code::trouble(digits);!trouble.isEmpty()) setError(trouble);
            else if (const auto ssh=SshHosts::typed(s)) connectHint->setText(tr("Opens SSH to %1: a terminal, files and tunnels.").arg(ssh->address()));
            else connectHint->setText(!parsed.fingerprint.isEmpty()?tr("Signed host ID · %1").arg(parsed.fingerprint):
                !parsed.link.isEmpty()?tr("An invitation link. Choose Connect."):connectNote());
        }
        const bool empty=s.isEmpty();paste->setAccessibleName(empty?tr("Paste"):tr("Clear"));fitPaste();
        paste->setIcon(ui::glyph(empty?Icon::Clipboard:Icon::Close,Tone::OnTint));
        paste->setToolTip(empty?tr("Paste a code or an invitation link"):tr("Clear the code"));
    });
    connect(paste,&QPushButton::clicked,this,[this]{
        if (!field->text().isEmpty()) {field->clear();field->setFocus();return;}
        const auto text=qApp->clipboard()->text().trimmed();
        const auto digits=Code::digits(text);
        if (digits.isEmpty() && DeviceId::verify(text).link.isEmpty() && !SshHosts::typed(text)) {
            setError(text.isEmpty()?tr("Nothing is copied yet. Type the code instead."):tr("What you copied is not a code or an invitation link."));
            field->setFocus();return;
        }
        field->setText(digits.isEmpty()?text:Code::grouped(digits));
        if (digits.isEmpty()) field->setCursorPosition(0);
        field->setFocus();
    });
    connect(field,&QLineEdit::returnPressed,this,&Home::join);
    connect(go,&QPushButton::clicked,this,&Home::join);
    // Let someone use this one.
    shareCard=frame("card");both->addWidget(shareCard,1);
    auto *s=column(shareCard,20,0);cardLayouts.append(s);
    title=row(s,12);title->addWidget(tile(Icon::Share),0,Qt::AlignTop);
    words=column(nullptr,0,2);title->addLayout(words,1);
    words->addWidget(new Elided(tr("Share this computer"),"heading"));
    shareNote=label("","note");words->addWidget(shareNote);
    s->addSpacing(16);
    auto *asked=row(s,4);auto *who=label(tr("The other person can"),"field");asked->addWidget(who,1);
    auto *more=button(tr("Options"),"link");more->setProperty("inline",true);
    more->setAccessibleName(tr("More sharing options"));more->setToolTip(tr("Choose screens, sound, files and more"));
    asked->addWidget(more);s->addSpacing(7);
    connect(more,&QPushButton::clicked,this,[this]{showPage(1);});
    quickLevel=new Segments(tr("The other person can"),{tr("Use this computer"),tr("Only watch")},
        {tr("They see the screen, use the mouse and keyboard, hear sound and copy files."),tr("They see the screen and cannot change anything.")});
    ui::fix(quickLevel,0,50);s->addWidget(quickLevel);
    for (auto *b:quickLevel->group->buttons()) b->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    connect(quickLevel->group,&QButtonGroup::idClicked,this,[this](int id){chooseLevel(id==0);});
    s->addStretch();s->addSpacing(16);
    openShare=primary(tr("Show code"));s->addWidget(openShare);
    openShare->setAccessibleDescription(tr("Shows a code to type on the other computer"));
    connect(openShare,&QPushButton::clicked,this,&Home::quickShare);

    howTo=frame("card");auto *how=column(howTo,20,14);
    how->addWidget(label(tr("How to connect two computers"),"heading"));
    auto *steps=horizontal(nullptr,18);how->addLayout(steps);
    const QStringList texts{tr("Open %1 on both computers.").arg(product),
        tr("On the computer you want to use, choose Show code."),
        tr("Type that code here, choose Connect, then Allow over there.")};
    for (int i=0;i<texts.size();++i) {
        auto *r=horizontal(nullptr,11);steps->addLayout(r,1);
        auto *number=label("","step");fillStep(number,i+1,false);r->addWidget(number,0,Qt::AlignTop);
        auto *text=label(texts[i],"body");text->setContentsMargins(0,4,0,0);r->addWidget(text,1,Qt::AlignTop);
    }
    v->addWidget(howTo);
    v->addStretch(1);
    connect(computers,&ComputerGrid::chosen,this,&Home::openComputer);
    connect(computers,&ComputerGrid::menuWanted,this,&Home::computerMenu);
    connect(computers,&ComputerGrid::wakeWanted,this,&Home::wakeComputer);
    connect(computers,&ComputerGrid::whyWanted,this,&Home::explainOffline);
    return scrolling(page);
}
void Home::fillStep(QLabel *step,int number,bool done) {
    step->setAlignment(Qt::AlignCenter);ui::fix(step,28,28);
    step->setAccessibleName(tr("Step %1%2").arg(number).arg(done?tr(", done"):""));
    setFlag(step,"done",done);
    if (done) mark(step,Icon::Check);
    else step->setText(QString::number(number));
}
// Only its icon where the code needs the room.
void Home::fitPaste() {
    const auto name=field->text().isEmpty()?tr("Paste"):tr("Clear");
    const bool room=connectCard->width()>=ui::dp(330);
    paste->setText(room?name:QString());
    if (inputBox->property("snug").toBool()!=!room) {setFlag(inputBox,"snug",!room);repolish(field);}
}
// Groups of four while someone types, like the other screen shows them.
void Home::shapeCode() {
    const auto text=field->text();
    const auto digits=Code::digits(text);
    if (digits.isEmpty() || digits.size()>Code::length) return;
    const auto shaped=Code::grouped(digits);
    if (shaped==text) return;
    const int before=int(Code::digits(text.left(field->cursorPosition())).size());
    field->setText(shaped);
    field->setCursorPosition(before+(before?(before-1)/4:0));
}
void Home::updateHome() {
    const bool personal=!team->signedIn() && !team->managed();
    const bool permit=team->role()!="guest" && team->role()!="viewer";
    const bool visiting=!sessions.isEmpty();
    computersArea->setVisible(personal && computers->count()>0);fitHome();
    howTo->setVisible(personal && !computers->count() && !visiting);
    sessionCard->setVisible(visiting);
    sessionList->setText(sessions.size()==1?tr("Show window"):tr("Open windows (%1)").arg(sessions.size()));
    shareCard->setVisible(permit && !visiting);
    openShare->setEnabled(permit && !visiting);
    quickLevel->setEnabled(personal && permit);
    // Wayland and some teams can only share for watching.
    quickLevel->group->button(0)->setEnabled(control->isEnabled());
    quickLevel->setCurrent(control->isEnabled() && preferControl()?0:1);
    const int allowed=personal?int(Saved::devices(true).size()):0;
    shareNote->setText(!personal?tr("Choose who may see it."):allowed?tr("%1 can also connect anytime.")
        .arg(allowed==1?tr("1 computer"):tr("%1 computers").arg(allowed)):tr("Shows a code that lets someone in."));
    const auto lasting=IdAccess::host();
    if (personal && lasting.on) shareNote->setText(tr("ID %1 works anytime with its password.").arg(Code::grouped(lasting.id)));
    if (idNote) idNote->setText(lasting.on?tr("On. The ID of this computer is %1.").arg(Code::grouped(lasting.id)):tr("Off."));
}
void Home::quickShare() {
    if (busy() || !sessions.isEmpty()) return;
    if (team->signedIn() || team->managed()) return showPage(1);
    refresh();
    setLevel(quickLevel->current()==0);
    // The Share page says what is missing, such as a screen.
    if (!share->isEnabled()) return showPage(1);
    host();
}
void Home::askForCode(const QString &computer) {
    showPage(0);
    field->setFocus(Qt::ShortcutFocusReason);
    connectHint->setText(tr("Choose Show code on %1, then type it here.").arg(computer));
    ui::announce(field,connectHint->text());
}
void Home::openComputer(const Saved::Device &device) {
    for (auto *s:sessions) if (s->computer==device.key && !device.key.isEmpty() && !s->ending()) return s->focus();
    if (device.key.isEmpty()) if (const auto id=IdAccess::idOf(device.name);!id.isEmpty()) return joinById(id);
    if (device.key.isEmpty() || presenceOf(device.key)==Presence::Removed) return askForCode(Saved::nameOf(device));
    // Read again, as its addresses may have changed since the card was made.
    for (const auto &d:Saved::devices(false)) if (d.key==device.key) return reconnect(d);
    refreshDevices();
}
void Home::computerMenu(const Saved::Device &device,QMenu *menu) {
    const auto name=Saved::nameOf(device);
    if (!device.key.isEmpty()) {
        menu->addAction(ui::glyph(Icon::Connect),tr("Connect"),this,[this,device]{openComputer(device);});
        addShells(menu,device.key);
        menu->addSeparator();
        menu->addAction(ui::glyph(Icon::ArrowUpRight),tr("Put on the desktop"),this,[this,device,name]{
            const auto place=QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
            if (Launch::shortcut(place,name,device.key).isEmpty()) showNotice(tr("Could not create a shortcut on the desktop."));
            else showNotice(tr("A shortcut to %1 is on your desktop.").arg(name),true);
        })->setObjectName("desktopShortcut");
        menu->addAction(ui::glyph(Icon::Pencil),tr("Rename…"),this,[this,device,name]{
            bool ok=false;
            const auto next=QInputDialog::getText(this,tr("Rename computer"),tr("Name on this computer"),QLineEdit::Normal,name,&ok);
            if (!ok) return;
            Saved::setNickname(device.key,next.trimmed()==device.name?QString():next);
            refreshDevices();
        });
    }
    if (!device.key.isEmpty() || !IdAccess::idOf(device.name).isEmpty()) {
        auto *wake=menu->addAction(ui::glyph(Icon::Bolt),tr("Wake up"),this,[this,device]{wakeComputer(device);});
        wake->setObjectName("wakeComputer");wake->setEnabled(!device.wake.isEmpty());
        wake->setToolTip(device.wake.isEmpty()?tr("Connect once while it is on, so that this computer learns how to wake it. Both need this version."):
                                               tr("Works in the same local network, if that computer is set up for Wake-on-LAN."));
    }
    menu->addAction(ui::glyph(Icon::Sliders),tr("Preferences…"),this,[this,device]{(new ComputerChoicesDialog(device,this))->open();})
        ->setObjectName("computerChoices");
    menu->addAction(ui::glyph(Icon::Trash,Tone::Danger),tr("Remove from this list…"),this,[this,device,name]{
        if (QMessageBox::question(this,tr("Remove computer"),tr("Remove %1 from this list? To connect again, you need a new code from it.").arg(name),
            QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)!=QMessageBox::Yes) return;
        // What was kept to sign in there over SSH goes too.
        for (const auto &h:SshHosts::devices()) if (h.device==device.key) Secrets::remove(h.account());
        if (device.key.isEmpty()) IdAccess::forget(IdAccess::idOf(device.name));
        if (!Saved::remove(device,false)) return showNotice(tr("Could not remove this computer."));
        ComputerChoices().save(device);
        refreshDevices();
    })->setObjectName("removeComputer");
}
// From here an answer that does not come looks the same for each of these, so
// it names them all, the likely ones first, with what helps.
void Home::explainOffline(const Saved::Device &device) {
    const auto name=Saved::nameOf(device);
    auto *dialog=new QDialog(this);dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setObjectName("offlineHelp");
    dialog->setWindowTitle(tr("%1 does not answer").arg(name));dialog->setMinimumWidth(ui::dp(500));
    auto *v=column(dialog,22,14);
    v->addWidget(new Elided(dialog->windowTitle(),"title"));
    v->addWidget(label(tr("From here it is not possible to tell which of these it is. Look at them in this order:"),"note"));
    const auto cause=[&](Icon glyph,const QString &title,const QString &help) {
        auto *r=row(v,12);r->addWidget(tile(glyph,36,19),0,Qt::AlignTop);
        auto *words=column(nullptr,0,2);r->addLayout(words,1);
        words->addWidget(label(title,"rowTitle"));words->addWidget(label(help,"note"));
    };
    cause(Icon::Moon,tr("It is off or asleep"),device.wake.isEmpty()?
        tr("Turn it on there. Once you have connected while it is on, this computer may learn how to wake it."):
        tr("Try to wake it up from here. That works in the same local network, if it is set up for Wake-on-LAN."));
    cause(Icon::Window,tr("%1 is not open there").arg(product),
        tr("After a restart, someone has to sign in first. To avoid that, turn on Open when I sign in there, in Settings, General."));
    cause(Icon::Users,tr("It is busy"),tr("Someone may be connected to it, or it is sharing its screen. Try again when they finish."));
    if (device.local) cause(Icon::Wifi,tr("You are on another network"),tr("This computer was saved for the same network only. Join that network, or connect with a new code over the internet."));
    else if (relayAccess()==RelayAccess::Disabled) cause(Icon::Globe,tr("Internet connections are off here"),tr("Only computers on the same network can be reached. You can turn them on in Settings, Connection."));
    else cause(Icon::Globe,tr("One of the two has no internet"),tr("Check the connection here, and that the other computer is online."));
    auto *actions=row(v);
    auto *test=button(tr("Check my connection"));test->setAutoDefault(false);actions->addWidget(test);
    connect(test,&QPushButton::clicked,this,[this,dialog]{dialog->accept();checkConnection();});
    actions->addStretch();
    auto *close=button(tr("Close"));close->setAutoDefault(false);actions->addWidget(close);
    connect(close,&QPushButton::clicked,dialog,&QDialog::reject);
    if (!device.wake.isEmpty()) {
        auto *wake=button(tr("Wake up"),"primary");wake->setDefault(true);actions->addWidget(wake);
        connect(wake,&QPushButton::clicked,this,[this,dialog,device]{dialog->accept();wakeComputer(device);});
    }
    dialog->open();fitDialog(dialog);
}
// Nothing answers a wake packet, so look whether the computer comes.
void Home::wakeComputer(const Saved::Device &device) {
    const auto name=Saved::nameOf(device);
    if (!Wake::send(device.wake)) return showNotice(tr("Could not reach the network."));
    qCInfo(lcNet).noquote()<<"Asked"<<name<<"to wake up.";
    waking.removeIf([&](const Waking &w){return w.device.key==device.key && w.device.name==device.name;});
    waking.append({device,{}});waking.last().since.start();
    showNotice(device.key.isEmpty()?tr("Asked %1 to wake up. Give it a minute, then choose Connect.").arg(name):
                                    tr("Asked %1 to wake up. This can take a few minutes.").arg(name),true);
    if (!wakeTimer) {
        wakeTimer=new QTimer(this);wakeTimer->setInterval(3000);
        connect(wakeTimer,&QTimer::timeout,this,&Home::followWaking);
    }
    wakeTimer->start();showPresence();
}
void Home::followWaking() {
    for (int i=int(waking.size())-1;i>=0;--i) {
        auto &w=waking[i];
        const auto name=Saved::nameOf(w.device);
        const auto state=w.device.key.isEmpty()?Presence::Checking:presenceOf(w.device.key);
        if (state==Presence::Online || state==Presence::Connected) {
            if (state==Presence::Online) showNotice(tr("%1 is ready to connect.").arg(name),true);
            waking.removeAt(i);continue;
        }
        // One packet can get lost, and nobody would know.
        if (w.asked<3) {++w.asked;Wake::send(w.device.wake);continue;}
        if (w.device.key.isEmpty()) {waking.removeAt(i);continue;}
        if (w.since.elapsed()<180000) continue;
        showNotice(tr("%1 has not answered yet. It may wait for someone to sign in, be on another network, or not be set up for Wake-on-LAN.").arg(name));
        waking.removeAt(i);
    }
    if (waking.isEmpty()) wakeTimer->stop();
    else checkPresence();
    showPresence();
}
void Home::joinCode(const QString &digits) {
    if (busy()) return;
    if (!Code::valid(digits)) {
        const auto trouble=Code::trouble(digits);
        const int left=Code::length-int(digits.size());
        setError(!trouble.isEmpty()?trouble:tr("A code has %1 digits. %2 more to go.").arg(Code::length).arg(left));
        field->setFocus();return;
    }
    if (Code::lasting(digits)) return joinById(digits);
    lastAttempt=[this,digits]{field->setText(Code::grouped(digits));joinCode(digits);};
    lookFor([digits](CodeSearch &s,RelayAccess relays){s.start(digits,relays);},[this](const QString &invitation){
        const auto parsed=DeviceId::verify(invitation);
        if (parsed.link.isEmpty() && (invitation.contains('#') || !Invite::parse(invitation).valid())) {
            leaveSession();
            return setError(tr("The other computer sent an invitation this version cannot use. Update %1 on both computers.").arg(product));
        }
        joinInvitation(parsed.link.isEmpty()?invitation:parsed.link);
    },[this,digits](int problem){
        field->setText(Code::grouped(digits));
        codeFailed(problem);
    });
}
void Home::lookFor(std::function<void(CodeSearch &,RelayAccess)> begin,std::function<void(const QString &)> found,std::function<void(int)> failed) {
    online=true;
    if (pages->currentIndex()!=3) previous=0;
    stopListeners();presence->cancel();
    search=std::make_unique<CodeSearch>();
    enterSession();
    stage(Stage::Connecting);
    status(tr("Looking for the other computer"),tr("Keep its code on the screen. This takes a few seconds."));
    qCInfo(lcApp)<<"Looks for the computer that shows the code someone typed.";
    connect(search.get(),&CodeSearch::found,this,[this,found](QString invitation){
        search.release()->deleteLater();
        found(invitation);
    });
    connect(search.get(),&CodeSearch::failed,this,[this,failed](CodeSearch::Problem problem){
        search.release()->deleteLater();
        leaveSession();
        failed(int(problem));
    });
    begin(*search,relayAccess());
}
void Home::codeFailed(int problem) {
    QString text;
    switch (CodeSearch::Problem(problem)) {
    case CodeSearch::Problem::Offline:
        text=tr("This computer has no internet connection, and nothing on this network shows that code.");break;
    case CodeSearch::Problem::NoWay:
        text=internetAccess->isChecked()?tr("Nothing on this network shows that code."):
            tr("Nothing on this network shows that code. To look further, turn on internet connections in Settings.");break;
    case CodeSearch::Problem::NotFound:
        text=tr("No computer shows that code right now. Check that its code is still on the screen, or choose Show code there again.");break;
    }
    qCInfo(lcApp).noquote()<<"The code led nowhere:"<<text;
    showNotice(text);
    offerRemedy(tr("Try again"),lastAttempt);
    field->setFocus();
}
}
