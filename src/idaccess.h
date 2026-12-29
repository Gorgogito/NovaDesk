#pragma once
#include <QByteArray>
#include <QDialog>
#include <QList>
#include <QString>
class QButtonGroup;
class QCheckBox;
class QLabel;
class QLineEdit;

// A permanent ID with a password, for reaching a computer where nobody chooses
// Allow. The person at that computer turns it on and may take it back anytime.
//
// Both computers turn ID and password into the same secret (Code::secret) and
// meet through it as with a short-lived code, see net/src/code.rs. A wrong
// password therefore reaches nobody. Neither computer stores the password: the
// host keeps the secret, and the viewer does if asked to remember it, both in
// the operating system's credential store.
namespace nova::IdAccess {
struct Host {
    QString id;        // Kept while this is off, so that it stays the same.
    bool on=false;
    bool control=true; // Or only watching.
};
Host host();
QByteArray hostSecret(); // Empty while it is off or cannot be read.
bool turnOn(const QString &id,const QByteArray &secret,bool control);
bool turnOff();
// Why a password will not do, or nothing.
QString weakness(const QString &password);
// What the host answers a visitor while it cannot let anyone in.
inline const QString engaged=QStringLiteral("nova:busy");

// Viewer: computers reached by ID, under the name they gave.
QString idOf(const QString &name);
QByteArray remembered(const QString &id);
void remember(const QString &id,const QString &name,const QByteArray &secret); // An empty secret is asked for each time.
void forget(const QString &id);

// Settings of this computer.
class Setup final : public QDialog {
public:
    explicit Setup(QWidget *parent);
private:
    void save();
    QString id;
    QLineEdit *password,*again;
    QLabel *problem;
    QButtonGroup *level;
};
// The viewer's question for the password.
class Ask final : public QDialog {
public:
    Ask(const QString &id,const QString &name,QWidget *parent);
    QByteArray secret; // Once accepted.
    bool keep() const;
private:
    QCheckBox *store;
};
}
