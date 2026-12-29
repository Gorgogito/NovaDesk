#pragma once
#include "model.h"
#include <QByteArray>
#include <QList>
#include <QObject>
#include <atomic>
#include <functional>
#include <memory>
class QUdpSocket;

// Connection codes: twelve digits that stand in for an invitation. One person
// reads them from a screen and another types them, on any network. No server
// keeps a list of codes. Both computers derive the same secret from the code
// and the day, and meet through it. See net/src/code.rs.
namespace nova {
struct Code {
    static constexpr int length=12;
    static QString create();
    // The permanent ID of a computer. It starts with 0, as no short-lived code does.
    static QString createLasting();
    static bool lasting(const QString &digits) {return valid(digits) && digits[0]=='0';}
    // The same 64 bytes as secret(), from a permanent ID and its password. It
    // stays the same every day. Takes about a third of a second, on purpose.
    static QByteArray secret(const QString &digits,const QString &password);
    // The digits of any script in what someone typed or pasted, without the
    // spaces and dashes between them. Empty if there is anything else.
    static QString digits(const QString &text);
    // The last digit checks the others, so a slip is noticed at once.
    static bool valid(const QString &digits);
    static QString grouped(const QString &digits); // "4821 0937 5516"
    // For the person who types: more to come, a slip, or nothing to say.
    static QString trouble(const QString &digits);
    static qint64 day();
    // Today and the day whose border is nearer, as clocks can differ.
    static QList<qint64> days(qint64 seconds);
    // 32 bytes of identity, 16 of proof and 16 to be found by on the same
    // network. Takes about a third of a second, on purpose.
    static QByteArray secret(const QString &digits,qint64 day);
    static constexpr quint16 nearbyPort=43134; // UDP
};
// Host: answers whoever types the code with the invitation.
class CodeDesk final : public QObject {
    Q_OBJECT
public:
    explicit CodeDesk(RelayAccess relays,QObject *parent=nullptr);
    // For a permanent ID: whoever proves the secret is announced with visited()
    // and waits for offer().
    CodeDesk(const QByteArray &secret,RelayAccess relays,QObject *parent=nullptr);
    ~CodeDesk() override;
    QString code() const {return digits;}
    void offer(const QString &invitation);
    void withdraw(); // Later visitors wait again.
signals:
    void visited();
    void failed(); // Nobody can find the code.
private:
    void open(const QByteArray &secret);
    void answerNearby();
    const QString digits;
    const RelayAccess relays;
    void *desk=nullptr;
    QUdpSocket *nearby=nullptr;
    QByteArray tag,words;
    int visits=0;
};
// Viewer: finds the invitation behind a code.
class CodeSearch final : public QObject {
    Q_OBJECT
public:
    enum class Problem { NotFound, Offline, NoWay };
    Q_ENUM(Problem)
    explicit CodeSearch(QObject *parent=nullptr):QObject(parent) {}
    ~CodeSearch() override {cancel();}
    void start(const QString &digits,RelayAccess relays);
    void start(const QByteArray &secret,RelayAccess relays); // Of a permanent ID.
    void cancel();
signals:
    void found(QString invitation);
    void failed(nova::CodeSearch::Problem problem);
private:
    void look(std::function<QList<QByteArray>()> secrets,RelayAccess relays);
    std::shared_ptr<std::atomic<quint8>> stop;
};
}
