// Access with a permanent ID and a password: a launcher turns it on, and a
// second process connects as another computer would, with its own settings.
// They find each other on this network, without the internet. Nobody chooses
// Allow. Shows this computer's screen to itself only and never sends input.
#include "home.h"
#include "code.h"
#include "idaccess.h"
#include "language.h"
#include "saveddevices.h"
#include "secretstore.h"
#include "wake.h"
#include <QApplication>
#include <QCheckBox>
#include <QDebug>
#include <QDir>
#include <QElapsedTimer>
#include <QLabel>
#include <QLineEdit>
#include <QNetworkInterface>
#include <QProcess>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QSslSocket>
#include <QStackedWidget>
#include <stdexcept>

using namespace nova;
namespace {
enum Outcome {Connected=0,Broken=1,Nobody=3,Busy=4};
void check(bool ok,const char *why) {if (!ok) throw std::runtime_error(why);}
template<class Done> bool until(int limit,Done done) {
    QElapsedTimer clock;clock.start();
    while (!done()) {
        if (clock.elapsed()>limit) return false;
        QApplication::processEvents(QEventLoop::AllEvents,20);
        QApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        QThread::msleep(2);
    }
    return true;
}
template<class T> T *visible(QWidget &in,const QString &name) {
    for (auto *w:in.findChildren<T *>(name)) if (w->isVisible()) return w;
    return nullptr;
}
QPushButton *named(QWidget &in,const QString &text) {
    for (auto *b:in.findChildren<QPushButton *>()) if (b->isVisible() && b->objectName()!="nav" && b->text()==text) return b;
    return nullptr;
}
bool says(QWidget &in,const QString &text) {
    for (auto *l:in.findChildren<QLabel *>()) if (l->isVisible() && l->text().contains(text)) return true;
    return false;
}
// Nothing is cut off, whatever the words.
void whole(QWidget *dialog) {
    until(100,[]{return false;});
    for (auto *w:dialog->findChildren<QWidget *>()) {
        if (!w->isVisible() || !(qobject_cast<QLabel *>(w) || qobject_cast<QPushButton *>(w) || qobject_cast<QLineEdit *>(w))) continue;
        const int needed=w->hasHeightForWidth()?w->heightForWidth(w->width()):w->minimumSizeHint().height();
        if (w->height()<needed) throw std::runtime_error(QString("Cut off: %1, %2 of %3").arg(w->objectName()).arg(w->height()).arg(needed).toStdString());
    }
}
void answer(Home &home,const QString &password,bool keep) {
    auto *ask=home.findChild<QDialog *>("askPassword");
    check(ask,"Nobody asked for the password");whole(ask);
    ask->findChild<QLineEdit *>("idPassword")->setText(password);
    ask->findChild<QCheckBox *>("rememberPassword")->setChecked(keep);
    named(*ask,"Connect")->click();
}
int viewer(const QString &id,const QString &password,bool keep) {
    Home home;home.show();
    if (id=="card") {
        // It got in before, so its card connects without a question.
        QPushButton *go=nullptr;
        for (auto *b:home.findChildren<QPushButton *>("soft")) if (b->isVisible() && b->property("savedKey").isValid()) go=b;
        check(go && go->text()=="Connect","No card for a computer reached by ID");
        go->click();
        check(!home.findChild<QDialog *>("askPassword"),"A remembered password was asked for");
    } else {
        visible<QLineEdit>(home,"embedded")->setText(Code::grouped(id));
        named(home,"Connect")->click();
        answer(home,password,keep);
    }
    int frames=0;
    QPointer<Viewer> window;
    int result=Broken;
    check(until(40000,[&]{
        if (!window) for (auto *w:QApplication::topLevelWidgets()) if (auto *v=qobject_cast<Viewer *>(w)) {
            window=v;
            QObject::connect(v,&Viewer::displayed,&home,[&](quint32){++frames;});
        }
        if (frames) {result=Connected;return true;}
        if (says(home,"No computer answers to this ID")) {
            // A remembered password that changed there can be typed again.
            if (id!="card" || password.isEmpty()) {result=Nobody;return true;}
            named(home,"Type the password again")->click();
            answer(home,password,keep);
        }
        if (says(home,"that computer is busy")) {result=Busy;return true;}
        return false;
    }),"Neither a picture nor a reason");
    if (window) {
        check(until(5000,[&]{return !Saved::devices(false).isEmpty() && !IdAccess::idOf(Saved::devices(false).first().name).isEmpty();}),"The computer was not listed");
        // Both are this computer, so it learns the adapters found here.
        check(until(5000,[&]{return Saved::devices(false).first().wake==Wake::adapters();}),"What wakes the computer was not kept");
        window->findChild<QPushButton *>("disconnect")->click();
        check(until(8000,[&]{return !window && home.isVisible();}),"The visit did not end");
    }
    return result;
}
int visit(const QStringList &arguments) {
    QProcess other;
    other.setProcessChannelMode(QProcess::ForwardedChannels);
    other.start(QApplication::applicationFilePath(),QStringList{"-platform",QApplication::platformName(),"--viewer"}+arguments);
    if (!until(60000,[&]{return other.state()==QProcess::NotRunning;})) {other.kill();other.waitForFinished();return Broken;}
    return other.exitStatus()==QProcess::NormalExit?other.exitCode():Broken;
}
void rules() {
    for (const char *weak:{"","short1","1234567890","aaaaaaaaaa","abababab"}) check(!IdAccess::weakness(weak).isEmpty(),"A weak password was taken");
    check(IdAccess::weakness("tren-azul-42").isEmpty(),"A good password was refused");
    for (int i=0;i<200;++i) {
        const auto id=Code::createLasting();
        check(Code::lasting(id) && Code::valid(id) && !Code::lasting(Code::create()),"IDs and codes look alike");
    }
    const QString id="012345678903";
    const auto one=Code::secret(id,QString::fromUtf8("contrase\u00f1a"));
    check(one.size()==64 && one==Code::secret(id,QString::fromUtf8("contrasen\u0303a")),"The same letters gave another secret");
    // Computed apart, with Python's hashlib. Another result would lock out
    // everyone who set up an ID or remembers a password.
    check(one.toHex()=="1a99e5109835503335ad3deb942408a69eb1871cf120ba43a38a13cf14bdac4e"
                       "773e6cc90800cda957eaafe71d152b38d330bcc91994951eb22a85764f207b08","The secret of an ID and its password changed");
    check(one!=Code::secret(id,QString("contrasena")) && one!=Code::secret("012345678914",QString::fromUtf8("contrase\u00f1a")),"Secrets repeat");
}
void setUp(Home &home,const QString &password,const QString &repeated) {
    if (!home.findChild<QDialog *>("idAccess")) home.findChild<QPushButton *>("idSetup")->click();
    auto *dialog=home.findChild<QDialog *>("idAccess");
    check(dialog,"No settings for access with ID and password");
    dialog->findChild<QLineEdit *>("idPassword")->setText(password);
    dialog->findChild<QLineEdit *>("idPasswordAgain")->setText(repeated);
    for (auto *b:dialog->findChildren<QPushButton *>()) if (b->property("role")=="save") b->click();
    until(200,[]{return false;});
    if ((dialog=home.findChild<QDialog *>("idAccess"))) whole(dialog);
}
void host() {
    Home home;home.show();
    check(!IdAccess::host().on && IdAccess::hostSecret().isEmpty(),"It is on by itself");
    setUp(home,"12345678","12345678");check(!IdAccess::host().on,"A weak password turned it on");
    setUp(home,"tren-azul-42","tren-azul-43");check(!IdAccess::host().on,"Two different passwords turned it on");
    setUp(home,"tren-azul-42","tren-azul-42");
    const auto id=IdAccess::host().id;
    check(IdAccess::host().on && Code::lasting(id) && !home.findChild<QDialog *>("idAccess"),"It did not turn on");
    QSettings prefs;
    for (const auto &key:prefs.allKeys()) check(!prefs.value(key).toByteArray().contains("tren-azul"),"The password was stored");
    until(1500,[]{return false;}); // The endpoint opens.

    check(visit({id,"tren-azul-43"})==Nobody,"A wrong password led somewhere");
    check(!home.findChild<QPushButton *>("revoke") || !says(home,"Someone connects"),"A wrong password showed something here");
    check(visit({id,"tren-azul-42","--keep"})==Connected,"The right password did not connect");
    check(Saved::devices(true).isEmpty(),"The visitor was saved as always allowed");
    until(1500,[]{return false;});
    check(visit({"card"})==Connected,"The remembered password did not connect");
    until(1500,[]{return false;});

    // An open question here keeps visitors out, and they learn why.
    home.findChild<QPushButton *>("idSetup")->click();
    auto *dialog=home.findChild<QDialog *>("idAccess");
    check(visit({"card"})==Busy,"A visitor did not learn that this computer is busy");
    dialog->reject();
    until(3500,[]{return false;});

    // A new password ends the old one, and the ID stays.
    setUp(home,"otro-tren-77","otro-tren-77");
    check(IdAccess::host().id==id,"The ID changed with the password");
    until(1500,[]{return false;});
    check(visit({"card"})==Nobody,"The old password still works");
    check(visit({"card","otro-tren-77"})==Connected,"The new password does not work");
    until(1500,[]{return false;});

    home.findChild<QPushButton *>("idSetup")->click();
    home.findChild<QPushButton *>("idOff")->click();
    check(!IdAccess::host().on && IdAccess::hostSecret().isEmpty(),"It did not turn off");
    until(1500,[]{return false;});
    check(visit({id,"otro-tren-77"})==Nobody,"It still lets people in after it was turned off");
}
// For looking at: NovaIdCheck -platform offscreen --pictures <folder> [language]
void pictures(const QString &folder,const QString &language) {
    check(Language::use(language),"No such language");
    QDir().mkpath(folder);
    const auto grab=[&](QWidget *w,const char *name){until(300,[]{return false;});check(w && w->grab().save(folder+"/"+name+".png"),"No picture");};
    Home home;home.resize(1180,820);home.show();
    home.findChild<QPushButton *>("idSetup")->click();
    grab(home.findChild<QDialog *>("idAccess"),"1-setup");
    setUp(home,"1234","1234");grab(home.findChild<QDialog *>("idAccess"),"2-weak");
    setUp(home,"tren-azul-42","tren-azul-42");
    home.findChild<QPushButton *>("idSetup")->click();
    grab(home.findChild<QDialog *>("idAccess"),"3-on");
    home.findChild<QDialog *>("idAccess")->reject();
    const auto id=IdAccess::host().id;
    IdAccess::Ask ask(id,"PC de la oficina",&home);ask.show();grab(&ask,"4-ask");whole(&ask);
    grab(&home,"5-home");
    for (auto *w=home.findChild<QWidget *>("idSetup");w && w!=&home;w=w->parentWidget())
        if (auto *stack=qobject_cast<QStackedWidget *>(w->parentWidget())) stack->setCurrentWidget(w);
    for (auto *area:home.findChildren<QScrollArea *>()) if (area->isAncestorOf(home.findChild<QWidget *>("idSetup"))) area->ensureWidgetVisible(home.findChild<QWidget *>("idSetup"));
    grab(&home,"6-settings");
    home.findChild<QPushButton *>("idSetup")->click();home.findChild<QPushButton *>("idOff")->click();
}
}
int main(int argc,char **argv) {
    QApplication app(argc,argv);app.setQuitOnLastWindowClosed(false);
    const auto arguments=app.arguments();
    const auto at=arguments.indexOf("--viewer");
    app.setOrganizationName("NovaDesk");app.setApplicationName(at<0?"NovaIdCheck":"NovaIdCheckViewer");
    QSslSocket::setActiveBackend("openssl");
    styleApp();
    try {
        if (at>=0) {
            QSettings().setValue("publicRelays",false);
            return viewer(arguments.value(at+1),arguments.value(at+2),arguments.contains("--keep"));
        }
        for (const char *name:{"NovaIdCheck","NovaIdCheckViewer"}) QSettings("NovaDesk",name).clear();
        QSettings().setValue("publicRelays",false);
        if (const auto to=arguments.indexOf("--pictures");to>=0) {pictures(arguments.value(to+1),arguments.value(to+2,"es"));return 0;}
        rules();
        bool adapter=false;
        for (const auto &ip:QNetworkInterface::allAddresses()) adapter=adapter || ip.isPrivateUse();
        if (adapter && !displays().isEmpty()) host();
        else qInfo()<<"SKIPPED: two computers, which needs a display and a private IPv4 address";
        for (const char *name:{"NovaIdCheck","NovaIdCheckViewer"}) QSettings("NovaDesk",name).clear();
        qInfo()<<"Access with ID and password passed";
        return 0;
    } catch (const std::exception &e) {
        qCritical().noquote()<<(at<0?"Host:":"Viewer:")<<e.what();
        return Broken;
    }
}
