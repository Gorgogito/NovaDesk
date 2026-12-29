#pragma once
#include "saveddevices.h"
#include <QDialog>
class QCheckBox;
class QComboBox;

namespace nova {
// How one saved computer opens here, apart from the settings for all of them.
// Zero and empty mean "as usual". They stay on this computer.
struct ComputerChoices {
    QString screen;        // The name of the monitor its windows open on.
    bool full=false,muted=false;
    int fps=0,height=0,mbps=0; // At most this. The other computer's own limits count too.
    bool operator==(const ComputerChoices &) const=default;
    static ComputerChoices of(const Saved::Device &device);
    bool save(const Saved::Device &device) const; // Nothing chosen removes the entry.
    // For the backup of the settings. What is unknown or impossible is left out.
    QJsonObject json() const;
    static ComputerChoices from(const QJsonObject &o);
    static inline const QString group="computerChoices/";
};
class ComputerChoicesDialog final : public QDialog {
public:
    ComputerChoicesDialog(const Saved::Device &device,QWidget *parent);
private:
    ComputerChoices chosen() const;
    ComputerChoices before;
    QComboBox *screen,*fps,*height,*mbps;
    QCheckBox *full,*muted;
};
}
