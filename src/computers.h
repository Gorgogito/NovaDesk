#pragma once
#include "presence.h"
#include "saveddevices.h"
#include <QWidget>
#include <functional>
class QGridLayout;
class QMenu;

namespace nova {
// The computers that let this one in, as cards. One click connects.
class ComputerGrid final : public QWidget {
    Q_OBJECT
public:
    // Cards for all computers, or for as many as fill `rows` lines.
    explicit ComputerGrid(int rows=0,QWidget *parent=nullptr);
    void setRows(int rows);
    ~ComputerGrid() override;
    void setComputers(const QList<Saved::Device> &devices);
    void showStates(const std::function<Presence::State(const QByteArray &)> &state,const std::function<bool(const QByteArray &)> &waking);
    int count() const {return int(cards.size());}
    int hiddenCount() const {return qMax(0,count()-shownCards);}
    // Puts the keyboard on a computer, so that Enter connects. False without its card.
    bool focusOn(const QByteArray &key);
signals:
    void arranged(); // Another number of cards fits.
    void chosen(nova::Saved::Device device);
    void wakeWanted(nova::Saved::Device device);
    void whyWanted(nova::Saved::Device device); // Why it does not answer.
    // Fills the menu of a card, each time it opens.
    void menuWanted(nova::Saved::Device device,QMenu *menu);
protected:
    void resizeEvent(QResizeEvent *event) override;
private:
    class Card;
    void arrange();
    QList<Card *> cards;
    QStringList shown;
    QGridLayout *grid;
    int rows,columns=0,shownCards=0;
};
}
