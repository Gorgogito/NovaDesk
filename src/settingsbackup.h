#pragma once
#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <optional>

// The settings of this computer in a file, to keep or to take to another one.
// Only what is on a list goes in. Never keys, passwords, the permanent ID, who
// may connect, or anything that lets someone in, so a file that comes from
// somewhere else cannot open this computer either.
namespace nova::SettingsBackup {
struct Content {
    QDateTime made;
    QJsonObject settings;              // By name. Null means "never changed".
    QJsonArray hosts,computers;        // SSH connections, and computers without NovaDesk.
    QJsonObject names,choices;         // What someone called saved computers, and how these open.
    int count() const;                 // How many of these say something.
};
QByteArray write();
// Nothing if it is not such a file, with the reason in `why`. Entries that
// are unknown or impossible are left out.
std::optional<Content> read(const QByteArray &file,QString *why);
// Settings become as they were. Lists get what they lack and keep the rest.
bool apply(const Content &content);
constexpr qint64 maxSize=1<<20;
}
