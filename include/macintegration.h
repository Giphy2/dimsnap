#ifndef MACINTEGRATION_H
#define MACINTEGRATION_H

#ifdef Q_OS_MAC

#include <QObject>

class MacIntegration : public QObject
{
    Q_OBJECT

public:
    static MacIntegration* instance();
    
    // Menu bar integration
    void setupMenuBar();
    void setDockIcon(bool visible);
    void bounceDockIcon();
    
    // Native notifications
    void sendNativeNotification(const QString &title, const QString &message);
    
    // Dark mode detection
    bool isDarkModeEnabled();
    
    // Retina support
    qreal getBackingScaleFactor();
    
private:
    explicit MacIntegration(QObject *parent = nullptr);
    ~MacIntegration();
    
    static MacIntegration *m_instance;
};

#endif // Q_OS_MAC
#endif // MACINTEGRATION_H
