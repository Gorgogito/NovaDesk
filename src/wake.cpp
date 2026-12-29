#include "wake.h"
#include "log.h"
#include <QHostAddress>
#include <QNetworkInterface>
#include <QSet>
#include <QUdpSocket>

namespace nova::Wake {
std::function<bool(const QByteArray &)> instead;
static bool usable(const QByteArray &mac) {
    // Addresses of groups, and none at all, belong to no adapter.
    return mac.size()==6 && !(quint8(mac[0])&1) && mac!=QByteArray(6,0);
}
bool valid(const QByteArray &adapters) {
    if (adapters.isEmpty() || adapters.size()%6 || adapters.size()>6*maxAdapters) return false;
    for (int i=0;i<adapters.size();i+=6) if (!usable(adapters.mid(i,6))) return false;
    return true;
}
QByteArray adapters() {
    QByteArray wired,wireless;
    for (const auto &face:QNetworkInterface::allInterfaces()) {
        const auto flags=face.flags();
        if (!(flags&QNetworkInterface::IsUp) || !(flags&QNetworkInterface::IsRunning) || flags&(QNetworkInterface::IsLoopBack|QNetworkInterface::IsPointToPoint)) continue;
        const bool wifi=face.type()==QNetworkInterface::Wifi;
        if (!wifi && face.type()!=QNetworkInterface::Ethernet) continue;
        const auto mac=QByteArray::fromHex(face.hardwareAddress().toLatin1().replace(':',QByteArray()));
        if (!usable(mac) || wired.contains(mac) || wireless.contains(mac)) continue;
        // Hyper-V, VMware, VirtualBox and Docker.
        static const QList<QByteArray> made{QByteArray::fromHex("00155d"),QByteArray::fromHex("005056"),QByteArray::fromHex("000c29"),
                                            QByteArray::fromHex("0a0027"),QByteArray::fromHex("080027"),QByteArray::fromHex("0242")};
        if (std::any_of(made.begin(),made.end(),[&](const QByteArray &start){return mac.startsWith(start);})) continue;
        const auto entries=face.addressEntries();
        if (std::none_of(entries.begin(),entries.end(),[](const QNetworkAddressEntry &e){return e.ip().protocol()==QAbstractSocket::IPv4Protocol && e.ip().isPrivateUse();})) continue;
        (wifi?wireless:wired)+=mac;
    }
    return (wired+wireless).left(6*maxAdapters);
}
QByteArray packet(const QByteArray &adapter) {return QByteArray(6,char(255))+adapter.repeated(16);}
bool send(const QByteArray &adapters) {
    if (!valid(adapters)) return false;
    // The general broadcast leaves through one adapter only, which may be that of a virtual machine or a VPN.
    QSet<QHostAddress> places{QHostAddress(QHostAddress::Broadcast)};
    for (const auto &face:QNetworkInterface::allInterfaces()) {
        if (!(face.flags()&QNetworkInterface::IsRunning) || face.flags()&QNetworkInterface::IsLoopBack) continue;
        for (const auto &e:face.addressEntries()) if (e.ip().protocol()==QAbstractSocket::IPv4Protocol && !e.broadcast().isNull()) places.insert(e.broadcast());
    }
    bool sent=false;
    QUdpSocket socket;
    for (int i=0;i<adapters.size();i+=6) {
        const auto bytes=packet(adapters.mid(i,6));
        if (instead) {sent|=instead(bytes);continue;}
        for (const auto &place:places) sent|=socket.writeDatagram(bytes,place,9)==bytes.size();
    }
    if (!sent) qCWarning(lcNet).noquote()<<"Could not send a wake packet:"<<socket.errorString();
    return sent;
}
}
