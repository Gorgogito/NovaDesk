#pragma once
#include <QByteArray>
#include <functional>

// Wake-on-LAN. A computer that sleeps or is off starts when its network
// adapter sees its own address 16 times in a row, if it is set up for that.
// Nothing answers, and routers don't pass it on, so it works in one network.
namespace nova::Wake {
constexpr int maxAdapters=4;
// Hardware addresses, 6 bytes each, one after the other.
bool valid(const QByteArray &adapters);
// Those of this computer that lead to a local network. Virtual ones are left out.
QByteArray adapters();
QByteArray packet(const QByteArray &adapter);
// Asks through every network of this computer. False if none took it.
bool send(const QByteArray &adapters);
// Tests listen here instead of sending.
extern std::function<bool(const QByteArray &packet)> instead;
}
