#ifndef HOTKEYMANAGER_H
#define HOTKEYMANAGER_H

#include <QObject>
#include <QKeySequence>
#include <QHash>
#include <QHotkey/qhotkey.h>

class HotkeyManager : public QObject
{
    Q_OBJECT

public:
    explicit HotkeyManager(QObject *parent = nullptr);
    ~HotkeyManager();

    bool registerHotkey(const QKeySequence &sequence, const QString &id);
    bool unregisterHotkey(const QString &id);
    void setHotkeyEnabled(const QString &id, bool enabled);

signals:
    void hotkeyActivated(const QString &id);

private slots:
    void onHotkeyPressed();

private:
    struct HotkeyData {
        QHotkey *hotkey;
        QString id;
        bool enabled;
    };
    
    QHash<QString, HotkeyData> m_hotkeys;
};

#endif // HOTKEYMANAGER_H