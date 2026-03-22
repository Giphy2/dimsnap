#include "platformmanager.h"
#include <QGuiApplication>
#include <QOperatingSystemVersion>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>
#include <QScreen>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#endif

#ifdef Q_OS_LINUX
#include <QGuiApplication>
#include <QProcess>
#endif

#ifdef Q_OS_MAC
#include <QProcess>
#include <QFile>
#endif

PlatformManager* PlatformManager::m_instance = nullptr;

PlatformManager::PlatformManager(QObject *parent)
    : QObject(parent)
{
#ifdef Q_OS_WIN
    m_platform = Windows;
#elif defined(Q_OS_MAC)
    m_platform = macOS;
#elif defined(Q_OS_LINUX)
    m_platform = Linux;
#else
    m_platform = PlatformUnknown;
#endif

    // Detect Linux display server
    if (m_platform == Linux) {
#ifdef Q_OS_LINUX
        if (QGuiApplication::platformName() == "xcb") {
            m_linuxServer = X11;
        } else {
            // Check for Wayland
            QProcess process;
            process.start("echo", QStringList() << "$XDG_SESSION_TYPE");
            process.waitForFinished();
            QString output = process.readAllStandardOutput().trimmed();
            if (output.contains("wayland", Qt::CaseInsensitive) || QGuiApplication::platformName() == "wayland") {
                m_linuxServer = Wayland;
            } else {
                m_linuxServer = ServerUnknown;
            }
        }
#endif
    }
}

PlatformManager::~PlatformManager()
{
}

PlatformManager* PlatformManager::instance()
{
    if (!m_instance) {
        m_instance = new PlatformManager();
    }
    return m_instance;
}

PlatformManager::Platform PlatformManager::currentPlatform() const
{
    return m_platform;
}

QString PlatformManager::platformName() const
{
    switch (m_platform) {
        case Windows: return "Windows";
        case macOS: return "macOS";
        case Linux: return "Linux";
        default: return "Unknown";
    }
}

QString PlatformManager::platformVersion() const
{
    QOperatingSystemVersion os = QOperatingSystemVersion::current();
    return QString("%1.%2.%3").arg(os.majorVersion())
                              .arg(os.minorVersion())
                              .arg(os.microVersion());
}

PlatformManager::LinuxDisplayServer PlatformManager::linuxDisplayServer() const
{
    return m_linuxServer;
}

bool PlatformManager::isWayland() const
{
    return m_linuxServer == Wayland;
}

bool PlatformManager::isX11() const
{
    return m_linuxServer == X11;
}

bool PlatformManager::isRetinaDisplay() const
{
#ifdef Q_OS_MAC
    // On macOS, check if any screen has devicePixelRatio > 1.0
    const auto screens = QGuiApplication::screens();
    for (QScreen *screen : screens) {
        if (screen->devicePixelRatio() > 1.0) {
            return true;
        }
    }
#endif
    return false;
}

qreal PlatformManager::devicePixelRatio() const
{
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    return primaryScreen ? primaryScreen->devicePixelRatio() : 1.0;
}

bool PlatformManager::isWindows10OrGreater() const
{
#ifdef Q_OS_WIN
    QOperatingSystemVersion win10(QOperatingSystemVersion::Windows, 10, 0);
    return QOperatingSystemVersion::current() >= win10;
#else
    return false;
#endif
}

bool PlatformManager::isDarkModeEnabled() const
{
#ifdef Q_OS_WIN
    // Windows dark mode detection
    HKEY hKey;
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegOpenKeyEx(HKEY_CURRENT_USER, 
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueEx(hKey, L"AppsUseLightTheme", nullptr, nullptr, 
                       reinterpret_cast<LPBYTE>(&value), &size);
        RegCloseKey(hKey);
        return value == 0;
    }
#elif defined(Q_OS_MAC)
    // macOS dark mode detection
    QProcess process;
    process.start("defaults", QStringList() << "read" << "-g" << "AppleInterfaceStyle");
    process.waitForFinished();
    QString output = process.readAllStandardOutput().trimmed();
    return output.contains("Dark", Qt::CaseInsensitive);
#endif
    return false;
}

QString PlatformManager::applicationDataPath() const
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path;
}

QString PlatformManager::cachePath() const
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path;
}

QString PlatformManager::logsPath() const
{
    QString path = applicationDataPath() + "/logs";
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path;
}

bool PlatformManager::installStartupItem(bool enable)
{
#ifdef Q_OS_WIN
    QSettings registry("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                       QSettings::NativeFormat);
    if (enable) {
        registry.setValue("DimSnap", QCoreApplication::applicationFilePath());
    } else {
        registry.remove("DimSnap");
    }
    return true;
    
#elif defined(Q_OS_MAC)
    QString plistPath = QDir::homePath() + "/Library/LaunchAgents/com.dimsnap.plist";
    if (enable) {
        QFile plist(plistPath);
        if (plist.open(QIODevice::WriteOnly)) {
            QTextStream stream(&plist);
            stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                   << "<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" "
                   << "\"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">\n"
                   << "<plist version=\"1.0\">\n<dict>\n"
                   << "    <key>Label</key><string>com.dimsnap</string>\n"
                   << "    <key>ProgramArguments</key><array>\n"
                   << "        <string>" << QCoreApplication::applicationFilePath() << "</string>\n"
                   << "    </array>\n"
                   << "    <key>RunAtLoad</key><true/>\n"
                   << "    <key>KeepAlive</key><false/>\n"
                   << "</dict>\n</plist>\n";
            plist.close();
            
            // Load the launch agent
            QProcess::execute("launchctl", QStringList() << "load" << plistPath);
        }
    } else {
        QProcess::execute("launchctl", QStringList() << "unload" << plistPath);
        QFile::remove(plistPath);
    }
    return true;
    
#elif defined(Q_OS_LINUX)
    QString autostartPath = QDir::homePath() + "/.config/autostart/dimsnap.desktop";
    if (enable) {
        QFile desktop(autostartPath);
        if (desktop.open(QIODevice::WriteOnly)) {
            QTextStream stream(&desktop);
            stream << "[Desktop Entry]\n"
                   << "Type=Application\n"
                   << "Name=DimSnap\n"
                   << "Comment=Precision Screenshot Tool\n"
                   << "Exec=" << QCoreApplication::applicationFilePath() << "\n"
                   << "Icon=dimsnap\n"
                   << "Hidden=false\n"
                   << "NoDisplay=false\n"
                   << "X-GNOME-Autostart-enabled=true\n";
            desktop.close();
            return true;
        }
    } else {
        QFile::remove(autostartPath);
    }
#endif
    return false;
}

bool PlatformManager::isStartupItemInstalled() const
{
#ifdef Q_OS_WIN
    QSettings registry("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                       QSettings::NativeFormat);
    return registry.contains("DimSnap");
    
#elif defined(Q_OS_MAC)
    QString plistPath = QDir::homePath() + "/Library/LaunchAgents/com.dimsnap.plist";
    return QFile::exists(plistPath);
    
#elif defined(Q_OS_LINUX)
    QString autostartPath = QDir::homePath() + "/.config/autostart/dimsnap.desktop";
    return QFile::exists(autostartPath);
#endif
    return false;
}
