#ifndef PLATFORMMANAGER_H
#define PLATFORMMANAGER_H

#include <QObject>
#include <QString>
#include <QVersionNumber>

class PlatformManager : public QObject
{
    Q_OBJECT

public:
    enum Platform {
        Windows,
        macOS,
        Linux,
        PlatformUnknown
    };
    
    enum LinuxDisplayServer {
        X11,
        Wayland,
        ServerUnknown
    };
    
    static PlatformManager* instance();
    
    // Platform detection
    Platform currentPlatform() const;
    QString platformName() const;
    QString platformVersion() const;
    
    // Linux specific
    LinuxDisplayServer linuxDisplayServer() const;
    bool isWayland() const;
    bool isX11() const;
    
    // macOS specific
    bool isRetinaDisplay() const;
    qreal devicePixelRatio() const;
    
    // Windows specific
    bool isWindows10OrGreater() const;
    bool isDarkModeEnabled() const;
    
    // File paths
    QString applicationDataPath() const;
    QString cachePath() const;
    QString logsPath() const;
    
    // System integration
    bool installStartupItem(bool enable);
    bool isStartupItemInstalled() const;
    
signals:
    void displayServerChanged(LinuxDisplayServer server);
    void themeChanged(bool isDarkMode);

private:
    explicit PlatformManager(QObject *parent = nullptr);
    ~PlatformManager();
    
    static PlatformManager *m_instance;
    Platform m_platform;
    LinuxDisplayServer m_linuxServer;
};

#endif // PLATFORMMANAGER_H
