#include "hotkeymanager.h"
#include <QDebug>

HotkeyManager::HotkeyManager(QObject *parent)
    : QObject(parent)
{
}

HotkeyManager::~HotkeyManager()
{
    // Clean up all hotkeys
    for (auto &data : m_hotkeys) {
        if (data.hotkey) {
            data.hotkey->deleteLater();
        }
    }
    m_hotkeys.clear();
}

bool HotkeyManager::registerHotkey(const QKeySequence &sequence, const QString &id)
{
    // Check if already registered
    if (m_hotkeys.contains(id)) {
        qWarning() << "Hotkey with id" << id << "already registered";
        return false;
    }
    
    // Create new hotkey
    QHotkey *hotkey = new QHotkey(sequence, true, this);
    
    if (!hotkey->isRegistered()) {
        qWarning() << "Failed to register hotkey" << sequence.toString();
        delete hotkey;
        return false;
    }
    
    // Store hotkey data
    HotkeyData data;
    data.hotkey = hotkey;
    data.id = id;
    data.enabled = true;
    
    m_hotkeys[id] = data;
    
    // Connect signal
    connect(hotkey, &QHotkey::activated, 
            this, &HotkeyManager::onHotkeyPressed);
    
    qDebug() << "Registered hotkey" << sequence.toString() << "with id" << id;
    return true;
}

bool HotkeyManager::unregisterHotkey(const QString &id)
{
    if (!m_hotkeys.contains(id)) {
        return false;
    }
    
    HotkeyData data = m_hotkeys[id];
    if (data.hotkey) {
        data.hotkey->setRegistered(false);
        data.hotkey->deleteLater();
    }
    
    m_hotkeys.remove(id);
    return true;
}

void HotkeyManager::setHotkeyEnabled(const QString &id, bool enabled)
{
    if (m_hotkeys.contains(id)) {
        m_hotkeys[id].enabled = enabled;
    }
}

void HotkeyManager::onHotkeyPressed()
{
    QHotkey *hotkey = qobject_cast<QHotkey*>(sender());
    if (!hotkey) return;
    
    // Find which hotkey was pressed
    for (auto it = m_hotkeys.begin(); it != m_hotkeys.end(); ++it) {
        if (it.value().hotkey == hotkey && it.value().enabled) {
            emit hotkeyActivated(it.key());
            break;
        }
    }
}