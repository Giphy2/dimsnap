#include "mainwindow.h"
#include <QMessageBox>
#include <QApplication>
#include <QGuiApplication>
#include <QScreen>
#include <QDebug>
#include "modeselector.h"
#include "dimensioninputdialog.h"
#include <captureoverlay.h>
#include <QTimer>
#include <settingsdialog.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_systemTray(nullptr)
    , m_hotkeyManager(nullptr)
{
    setupSystemTray();
    setupHotkeys();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupSystemTray()
{
    m_systemTray = new SystemTray(this);
    
    connect(m_systemTray, &SystemTray::captureRequested, 
            this, &MainWindow::onCaptureRequested);
    connect(m_systemTray, &SystemTray::settingsRequested, 
            this, &MainWindow::onSettingsRequested);
    connect(m_systemTray, &SystemTray::quitRequested, 
            this, &MainWindow::onQuitRequested);
    
    m_systemTray->show();
}

void MainWindow::setupHotkeys()
{
    m_hotkeyManager = new HotkeyManager(this);
    
    connect(m_hotkeyManager, &HotkeyManager::hotkeyActivated, 
            this, &MainWindow::onHotkeyActivated);
    
    // Register default hotkey
    if (!m_hotkeyManager->registerHotkey(QKeySequence("Ctrl+Shift+D"), "capture")) {
        qWarning() << "Failed to register capture hotkey";
        // Show a warning but don't crash
        m_systemTray->showMessage(
            "DimSnap Warning",
            "Could not register global hotkey Ctrl+Shift+D.\n"
            "You can still use the system tray menu to capture.",
            QSystemTrayIcon::Warning,
            3000
        );
    }
}

void MainWindow::onCaptureRequested()
{
    showCaptureOverlay();
}

void MainWindow::onQuitRequested()
{
    qApp->quit();
}

void MainWindow::onHotkeyActivated(const QString &id)
{
    if (id == "capture") {
        showCaptureOverlay();
    }
}

void MainWindow::showCaptureOverlay()
{
    // Hide main window if it's visible
    hide();
    
    // Small delay to ensure the main window is hidden
    QTimer::singleShot(100, [this]() {
        ModeSelector modeSelector;

        // Center the dialog on primary screen.
        if (QScreen *screen = QGuiApplication::primaryScreen()) {
            const QRect screenGeo = screen->geometry();
            modeSelector.move(screenGeo.center() - modeSelector.rect().center());
        }

        const int result = modeSelector.exec();
        if (result != QDialog::Accepted) {
            qDebug() << "Capture cancelled from mode selection";
            return;
        }

        const ModeSelector::CaptureMode selectedMode = modeSelector.getSelectedMode();

        CaptureOverlay *overlay = nullptr;
        if (selectedMode == ModeSelector::PrecisionMode) {
            double width, height;
            Unit unit;
            {
                DimensionInputDialog dimensionDialog;
                if (dimensionDialog.exec() != QDialog::Accepted) {
                    qDebug() << "Capture cancelled from dimension dialog";
                    return;
                }
                width = dimensionDialog.getWidth();
                height = dimensionDialog.getHeight();
                unit = dimensionDialog.getUnit();
            } // Dialog destroyed, now wait for OS compositor to clear it
            
            QTimer::singleShot(400, [this, selectedMode, width, height, unit]() {
                CaptureOverlay *overlay = new CaptureOverlay(
                    nullptr,
                    selectedMode,
                    width,
                    height,
                    unit);
                
                connect(overlay, &CaptureOverlay::destroyed, [this]() {
                    qDebug() << "Capture overlay closed";
                });
                overlay->show();
            });
        } else {
            // FreeDraw mode, just wait for ModeSelector to clear
            QTimer::singleShot(400, [this, selectedMode]() {
                CaptureOverlay *overlay = new CaptureOverlay(nullptr, selectedMode);
                connect(overlay, &CaptureOverlay::destroyed, [this]() {
                    qDebug() << "Capture overlay closed";
                });
                overlay->show();
            });
        }
    });
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Hide instead of close when user clicks X
    hide();
    event->ignore();
}

void MainWindow::onSettingsRequested()
{
    SettingsDialog dialog(this);
    dialog.exec();
}