#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>
#include "systemtray.h"
#include "hotkeymanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onCaptureRequested();
    void onSettingsRequested();
    void onQuitRequested();
    void onHotkeyActivated(const QString &id);
    void showCaptureOverlay();

private:
    void setupSystemTray();
    void setupHotkeys();
    
    SystemTray *m_systemTray;
    HotkeyManager *m_hotkeyManager;
};

#endif // MAINWINDOW_H