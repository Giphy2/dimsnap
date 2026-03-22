#ifndef WINDOWSINTEGRATION_H
#define WINDOWSINTEGRATION_H

#ifdef Q_OS_WIN

#include <QObject>
#include <windows.h>

class WindowsIntegration : public QObject
{
    Q_OBJECT

public:
    static WindowsIntegration* instance();
    
    // Taskbar integration
    void setTaskbarProgress(int percentage);
    void setTaskbarOverlayIcon(const QString &iconPath);
    void flashTaskbarWindow();
    
    // Window effects
    void enableAcrylicBlur(HWND hwnd);
    void setDarkTitleBar(HWND hwnd);
    
    // Registry operations
    bool setFileAssociation(const QString &extension, const QString &appName);
    bool removeFileAssociation(const QString &extension);
    
private:
    explicit WindowsIntegration(QObject *parent = nullptr);
    ~WindowsIntegration();
    
    static WindowsIntegration *m_instance;
    HWND m_mainWindow;
};

#endif // Q_OS_WIN
#endif // WINDOWSINTEGRATION_H
