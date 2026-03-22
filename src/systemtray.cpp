#include "systemtray.h"
#include <QApplication>

SystemTray::SystemTray(QObject *parent)
    : QSystemTrayIcon(parent)
    , m_menu(nullptr)
    , m_captureAction(nullptr)
    , m_settingsAction(nullptr)
    , m_quitAction(nullptr)
{
    setIcon(QIcon(":/icons/dimsnap.png")); // We'll create this icon later
    setToolTip("DimSnap - Click to capture");
    
    setupMenu();
    
    connect(this, &SystemTray::activated, 
            this, &SystemTray::onActivated);
}

SystemTray::~SystemTray()
{
    if (m_menu) {
        delete m_menu;
    }
}

void SystemTray::setupMenu()
{
    m_menu = new QMenu();
    
    m_captureAction = new QAction("Capture (Ctrl+Shift+D)", m_menu);
    connect(m_captureAction, &QAction::triggered, 
            this, &SystemTray::captureRequested);
    
    m_settingsAction = new QAction("Settings", m_menu);
    connect(m_settingsAction, &QAction::triggered, 
            this, &SystemTray::settingsRequested);
    
    m_quitAction = new QAction("Quit", m_menu);
    connect(m_quitAction, &QAction::triggered, 
            this, &SystemTray::quitRequested);
    
    m_menu->addAction(m_captureAction);
    m_menu->addSeparator();
    m_menu->addAction(m_settingsAction);
    m_menu->addSeparator();
    m_menu->addAction(m_quitAction);
    
    setContextMenu(m_menu);
}

void SystemTray::onActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) {
        emit captureRequested();
    }
}