#include "computers.h"
#include "language.h"
#include "idaccess.h"
#include "parts.h"
#include <QDateTime>
#include <QGridLayout>
#include <QLocale>
#include <QMenu>
#include <QResizeEvent>

namespace nova {
using namespace parts;
namespace {
QString lastUsed(qint64 seconds) {
    if (!seconds) return tr("Not used yet");
    const auto at=QDateTime::fromSecsSinceEpoch(seconds);
    const QLocale locale(Language::current());
    const auto time=locale.toString(at.time(),QLocale::ShortFormat);
    const auto days=at.date().daysTo(QDate::currentDate());
    return days==0?tr("Used today at %1").arg(time):days==1?tr("Used yesterday at %1").arg(time):
        tr("Used on %1").arg(locale.toString(at.date(),QLocale::ShortFormat));
}
}
class ComputerGrid::Card final : public QFrame {
public:
    Card(ComputerGrid *owner,const Saved::Device &device,bool latest):QFrame(owner),device(device) {
        setObjectName("card");setAccessibleName(Saved::nameOf(device));
        auto *v=column(this,14,12);
        auto *top=row(v,11);
        top->addWidget(tile(Icon::Monitor,38,20),0,Qt::AlignTop);
        auto *words=column(nullptr,0,3);top->addLayout(words,1);
        words->addWidget(new Elided(Saved::nameOf(device),"rowTitle"));
        auto *state=row(words,6);
        dot=new StatusDot;state->addWidget(dot,0,Qt::AlignVCenter);
        word=label("","presence");state->addWidget(word,1);
        auto *more=action("",Icon::More,"quiet",Tone::Muted);
        more->setAccessibleName(tr("More for %1").arg(Saved::nameOf(device)));more->setToolTip(tr("More"));
        ui::fix(more,32,32);
        top->addWidget(more,0,Qt::AlignTop);
        QObject::connect(more,&QPushButton::clicked,owner,[=,this]{
            // On its own, as the list of cards can change while it is open.
            auto *menu=new QMenu(owner);menu->setAttribute(Qt::WA_DeleteOnClose);menu->setToolTipsVisible(true);
            emit owner->menuWanted(this->device,menu);
            if (menu->isEmpty()) menu->deleteLater();
            else menu->popup(more->mapToGlobal(QPoint(0,more->height()+2)));
        });
        auto *past=row(v,8);
        last=new Elided({},"subtle");past->addWidget(last,1);
        why=button(tr("Why?"),"link");why->setProperty("inline",true);why->setAccessibleName(tr("Why %1 does not answer").arg(Saved::nameOf(device)));
        why->hide();past->addWidget(why);
        QObject::connect(why,&QPushButton::clicked,owner,[=,this]{emit owner->whyWanted(this->device);});
        go=button(tr("Connect"),"soft");ui::fix(go,0,38);
        go->setProperty("savedKey",device.key);go->setProperty("title",Saved::nameOf(device));
        go->setObjectName("soft");go->setProperty("latest",latest);
        auto *ways=row(v,8);ways->addWidget(go,1);
        wake=button(tr("Wake up"));ui::fix(wake,0,38);wake->setObjectName("wake");
        wake->setAccessibleName(tr("Wake up %1").arg(Saved::nameOf(device)));
        wake->setToolTip(tr("Works in the same local network, if that computer is set up for Wake-on-LAN."));
        wake->hide();ways->addWidget(wake,1);
        QObject::connect(wake,&QPushButton::clicked,owner,[=,this]{emit owner->wakeWanted(this->device);});
        QObject::connect(go,&QPushButton::clicked,owner,[=,this]{emit owner->chosen(this->device);});
        show(device.key.isEmpty()?Presence::Removed:Presence::Checking);
    }
    void show(Presence::State state,bool waking=false) {
        auto words=Presence::label(state);
        const bool known=device.key.isEmpty() && !IdAccess::idOf(device.name).isEmpty();
        if (known) words={tr("ID and password"),tr("Connects with the ID of this computer and its password.")};
        else if (device.key.isEmpty()) words={tr("New code needed"),tr("This computer lets you in once for each code.")};
        else if (waking && state!=Presence::Online && state!=Presence::Connected) {
            words={tr("Waking up…"),tr("Asked it to wake up. Give it a minute.")};state=Presence::Checking;
        }
        // Whether one reached by ID is on shows only when connecting.
        const bool offer=!device.wake.isEmpty() && (known || (!device.key.isEmpty() && state==Presence::Offline));
        if (!offer && wake->hasFocus()) go->setFocus(Qt::OtherFocusReason);
        wake->setVisible(offer);
        const bool silent=!device.key.isEmpty() && state==Presence::Offline;
        if (!silent && why->hasFocus()) go->setFocus(Qt::OtherFocusReason);
        why->setVisible(silent);last->say(lastUsed(device.used));
        dot->show(state);
        word->setText(words.text);word->setToolTip(words.hint);
        word->setProperty("status",int(state));repolish(word);
        const auto name=Saved::nameOf(device);
        go->setText(state==Presence::Connected?tr("Show"):state==Presence::Removed && !known?tr("Enter new code"):tr("Connect"));
        go->setProperty("status",int(state));go->setProperty("statusText",words.text);
        go->setAccessibleName(state==Presence::Connected?tr("Show %1").arg(name):state==Presence::Removed && !known?tr("Enter a new code for %1").arg(name):tr("Connect to %1").arg(name));
        go->setAccessibleDescription(words.text+". "+words.hint);
        go->setToolTip(words.hint);
    }
    void choose() {go->setFocus(Qt::ShortcutFocusReason);setFlag(this,"active",true);}
    using QFrame::show;
    const Saved::Device device;
private:
    StatusDot *dot;
    QLabel *word;
    Elided *last;
    QPushButton *go,*wake,*why;
};
ComputerGrid::ComputerGrid(int rows,QWidget *parent):QWidget(parent),rows(rows) {
    grid=new QGridLayout(this);grid->setContentsMargins(0,0,0,0);grid->setSpacing(14);
    setAccessibleName(tr("Your computers"));
}
ComputerGrid::~ComputerGrid()=default;
void ComputerGrid::setComputers(const QList<Saved::Device> &devices) {
    // The same computers keep their cards, and whoever uses the keyboard their place.
    QStringList next;
    for (const auto &d:devices) next.append(QString::fromLatin1(d.key.toHex())+Saved::nameOf(d)+QChar(d.shell.isEmpty()?'-':'+')+(d.key.isEmpty()?IdAccess::idOf(d.name):QString())+QString::fromLatin1(d.wake.toHex())+QString::number(d.used));
    if (next==shown) return;
    shown=next;
    for (auto *card:std::exchange(cards,{})) {card->hide();card->deleteLater();}
    bool latest=true;
    for (const auto &device:devices) {
        cards.append(new Card(this,device,latest && !device.key.isEmpty()));
        if (!device.key.isEmpty()) latest=false;
    }
    columns=0;
    arrange();
}
void ComputerGrid::showStates(const std::function<Presence::State(const QByteArray &)> &state,const std::function<bool(const QByteArray &)> &waking) {
    for (auto *card:cards) if (!card->device.key.isEmpty()) card->show(state(card->device.key),waking(card->device.key));
}
bool ComputerGrid::focusOn(const QByteArray &key) {
    for (auto *card:cards) if (card->device.key==key && !card->isHidden()) {card->choose();return true;}
    return false;
}
void ComputerGrid::setRows(int next) {
    if (rows==next) return;
    rows=next;columns=0;
    arrange();
}
void ComputerGrid::arrange() {
    const int wanted=qBound(1,(width()+grid->spacing())/(ui::dp(230)+grid->spacing()),4);
    if (wanted==columns) return;
    while (auto *item=grid->takeAt(0)) delete item;
    for (int i=0;i<4;++i) grid->setColumnStretch(i,i<wanted?1:0);
    shownCards=rows?qMin(int(cards.size()),rows*wanted):int(cards.size());
    for (int i=0;i<cards.size();++i) {
        cards[i]->setVisible(i<shownCards);
        if (i<shownCards) grid->addWidget(cards[i],i/wanted,i%wanted);
    }
    columns=wanted;
    emit arranged();
}
void ComputerGrid::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    arrange();
}
}
