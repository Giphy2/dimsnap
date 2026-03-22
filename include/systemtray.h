#ifndef SYSTEMTRAY_H
#define SYSTEMTRAY_H

#include <QObject>
#include <QSystemTrayIcon>
#include <QMenu>

class SystemTray : public QSystemTrayIcon
{
    Q_OBJECT

public:
    explicit SystemTray(QObject *parent = nullptr);
    ~SystemTray();

signals:
    void captureRequested();
    void settingsRequested();
    void quitRequested();

private slots:
    void onActivated(QSystemTrayIcon::ActivationReason reason);

private:
    void setupMenu();
    
    QMenu *m_menu;
    QAction *m_captureAction;
    QAction *m_settingsAction;
    QAction *m_quitAction;
};

#endif // SYSTEMTRAY_H