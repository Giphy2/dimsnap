#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QPushButton>
#include <QFileDialog>
#include <QKeySequenceEdit>
#include <QSlider>
#include <QLabel>
#include "settings.h"
#include "unitconverter.h"

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

private slots:
    void saveSettings();
    void browseSaveLocation();
    void resetToDefaults();
    void testCapture();
    void onOpacityChanged(int value);
    void onFormatChanged(int index);

private:
    void setupUI();
    void loadSettings();
    void setupSystemStartup(bool enable);
    
    QTabWidget *m_tabWidget;
    
    // General tab
    QCheckBox *m_startWithSystem;
    QCheckBox *m_minimizeToTray;
    QCheckBox *m_showNotifications;
    
    // Capture tab
    QComboBox *m_defaultUnit;
    QLineEdit *m_saveLocation;
    QPushButton *m_browseButton;
    QCheckBox *m_autoCopy;
    QCheckBox *m_autoSave;
    QLineEdit *m_filenamePattern;
    QComboBox *m_imageFormat;
    QSpinBox *m_jpegQuality;
    QLabel *m_qualityLabel;
    
    // Hotkeys tab
    QKeySequenceEdit *m_captureHotkey;
    QKeySequenceEdit *m_cancelHotkey;
    
    // Overlay tab
    QSlider *m_overlayOpacity;
    QLabel *m_opacityValue;
    QComboBox *m_overlayColor;
    QSpinBox *m_borderThickness;
    QComboBox *m_borderColor;
    
    // Advanced tab
    QCheckBox *m_includeCursor;
    QCheckBox *m_delayCapture;
    QSpinBox *m_delaySeconds;
    QCheckBox *m_rememberLastDimensions;
    
    Settings *m_settings;
    UnitConverter m_converter;
    
    // Buttons
    QPushButton *m_saveButton;
    QPushButton *m_cancelButton;
    QPushButton *m_resetButton;
    QPushButton *m_testButton;
};

#endif // SETTINGSDIALOG_H