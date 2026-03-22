#ifndef LINUXINTEGRATION_H
#define LINUXINTEGRATION_H

#ifdef Q_OS_LINUX

#include <QObject>
#include <QPixmap>

class LinuxIntegration : public QObject
{
    Q_OBJECT

public:
    static LinuxIntegration* instance();
    
    // Display server detection
    bool isWayland();
    bool isX11();
    
    // System tray improvements
    void setupSystemTray();
    
    // Screenshot optimizations
    QPixmap captureScreenWayland();
    QPixmap captureScreenX11();
    
    // Desktop integration
    bool registerWithDesktop();
    
private:
    explicit LinuxIntegration(QObject *parent = nullptr);
    ~LinuxIntegration();
    
    static LinuxIntegration *m_instance;
    bool m_isWayland;
};

#endif // Q_OS_LINUX
#endif // LINUXINTEGRATION_H
