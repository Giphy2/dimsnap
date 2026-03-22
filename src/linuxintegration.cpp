#ifdef Q_OS_LINUX

#include "linuxintegration.h"
#include <QGuiApplication>
#include <QProcess>
#include <QDebug>
#include <QScreen>
#include <QStandardPaths>
#include <QCoreApplication>
#include <QFile>
#include <QTextStream>

LinuxIntegration* LinuxIntegration::m_instance = nullptr;

LinuxIntegration::LinuxIntegration(QObject *parent)
    : QObject(parent)
    , m_isWayland(false)
{
    // Detect Wayland
    QByteArray sessionType = qgetenv("XDG_SESSION_TYPE");
    if (sessionType == "wayland") {
        m_isWayland = true;
    }
}

LinuxIntegration::~LinuxIntegration()
{
}

LinuxIntegration* LinuxIntegration::instance()
{
    if (!m_instance) {
        m_instance = new LinuxIntegration();
    }
    return m_instance;
}

bool LinuxIntegration::isWayland()
{
    return m_isWayland;
}

bool LinuxIntegration::isX11()
{
    return !m_isWayland && QGuiApplication::platformName() == "xcb";
}

void LinuxIntegration::setupSystemTray()
{
    // On some Linux DEs, system tray needs special handling
    if (isWayland()) {
        // Wayland might need different approach
        qDebug() << "Setting up system tray for Wayland";
    } else {
        // X11 system tray
        qDebug() << "Setting up system tray for X11";
    }
}

QPixmap LinuxIntegration::captureScreenWayland()
{
    // Wayland screenshot via pipewire or grim
    QPixmap pixmap;
    
    QProcess process;
    process.start("grim", QStringList() << "-");
    if (process.waitForFinished(3000)) {
        QByteArray data = process.readAllStandardOutput();
        if (!data.isEmpty()) {
            pixmap.loadFromData(data);
        }
    }
    
    return pixmap;
}

QPixmap LinuxIntegration::captureScreenX11()
{
    // X11 screenshot via QScreen
    QScreen *screen = QGuiApplication::primaryScreen();
    if (screen) {
        return screen->grabWindow(0);
    }
    return QPixmap();
}

bool LinuxIntegration::registerWithDesktop()
{
    // Install .desktop file for application menu
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::ApplicationsLocation);
    QString desktopFile = desktopPath + "/dimsnap.desktop";
    
    QFile file(desktopFile);
    if (file.open(QIODevice::WriteOnly)) {
        QTextStream stream(&file);
        stream << "[Desktop Entry]\n"
               << "Type=Application\n"
               << "Name=DimSnap\n"
               << "Comment=Precision Screenshot Tool\n"
               << "Exec=" << QCoreApplication::applicationFilePath() << "\n"
               << "Icon=dimsnap\n"
               << "Terminal=false\n"
               << "Categories=Graphics;Utility;\n"
               << "StartupNotify=true\n";
        file.close();
        return true;
    }
    
    return false;
}

#endif // Q_OS_LINUX
