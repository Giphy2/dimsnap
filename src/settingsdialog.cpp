#include "settingsdialog.h"
#include "screencapture.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QSettings>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , m_settings(Settings::instance())
{
    setupUI();
    loadSettings();
}

SettingsDialog::~SettingsDialog()
{
}

void SettingsDialog::setupUI()
{
    setWindowTitle("DimSnap Settings");
    setMinimumWidth(500);
    setMinimumHeight(400);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Create tab widget
    m_tabWidget = new QTabWidget(this);
    
    // === General Tab ===
    QWidget *generalTab = new QWidget();
    QVBoxLayout *generalLayout = new QVBoxLayout(generalTab);
    
    QGroupBox *startupGroup = new QGroupBox("Startup");
    QVBoxLayout *startupLayout = new QVBoxLayout(startupGroup);
    m_startWithSystem = new QCheckBox("Start DimSnap when system starts");
    m_minimizeToTray = new QCheckBox("Minimize to system tray instead of closing");
    startupLayout->addWidget(m_startWithSystem);
    startupLayout->addWidget(m_minimizeToTray);
    generalLayout->addWidget(startupGroup);
    
    QGroupBox *notificationsGroup = new QGroupBox("Notifications");
    QVBoxLayout *notifyLayout = new QVBoxLayout(notificationsGroup);
    m_showNotifications = new QCheckBox("Show desktop notifications");
    notifyLayout->addWidget(m_showNotifications);
    generalLayout->addWidget(notificationsGroup);
    
    generalLayout->addStretch();
    m_tabWidget->addTab(generalTab, "General");
    
    // === Capture Tab ===
    QWidget *captureTab = new QWidget();
    QFormLayout *captureLayout = new QFormLayout(captureTab);
    captureLayout->setSpacing(15);
    
    m_defaultUnit = new QComboBox();
    for (Unit unit : m_converter.getAvailableUnits()) {
        m_defaultUnit->addItem(m_converter.unitToString(unit));
    }
    captureLayout->addRow("Default Unit:", m_defaultUnit);
    
    QHBoxLayout *locationLayout = new QHBoxLayout();
    m_saveLocation = new QLineEdit();
    m_browseButton = new QPushButton("Browse...");
    locationLayout->addWidget(m_saveLocation);
    locationLayout->addWidget(m_browseButton);
    captureLayout->addRow("Save Location:", locationLayout);
    
    m_autoCopy = new QCheckBox("Auto-copy to clipboard after capture");
    captureLayout->addRow("", m_autoCopy);
    
    m_autoSave = new QCheckBox("Auto-save to file");
    captureLayout->addRow("", m_autoSave);
    
    m_filenamePattern = new QLineEdit();
    m_filenamePattern->setPlaceholderText("DimSnap_yyyy-MM-dd_hh-mm-ss");
    captureLayout->addRow("Filename Pattern:", m_filenamePattern);
    
    QHBoxLayout *formatLayout = new QHBoxLayout();
    m_imageFormat = new QComboBox();
    m_imageFormat->addItems({"PNG (Lossless)", "JPEG (Compressed)", "WebP (Modern)"});
    m_jpegQuality = new QSpinBox();
    m_jpegQuality->setRange(1, 100);
    m_jpegQuality->setValue(85);
    m_jpegQuality->setSuffix("%");
    m_qualityLabel = new QLabel("Quality:");
    formatLayout->addWidget(m_imageFormat);
    formatLayout->addWidget(m_qualityLabel);
    formatLayout->addWidget(m_jpegQuality);
    formatLayout->addStretch();
    captureLayout->addRow("Image Format:", formatLayout);
    
    m_tabWidget->addTab(captureTab, "Capture");
    
    // === Hotkeys Tab ===
    QWidget *hotkeyTab = new QWidget();
    QFormLayout *hotkeyLayout = new QFormLayout(hotkeyTab);
    hotkeyLayout->setSpacing(15);
    
    m_captureHotkey = new QKeySequenceEdit();
    hotkeyLayout->addRow("Start Capture:", m_captureHotkey);
    
    m_cancelHotkey = new QKeySequenceEdit();
    hotkeyLayout->addRow("Cancel Capture:", m_cancelHotkey);
    
    QLabel *hotkeyInfo = new QLabel(
        "Note: Hotkeys are global and work even when DimSnap is in the background.\n"
        "Avoid using common system shortcuts."
    );
    hotkeyInfo->setWordWrap(true);
    hotkeyInfo->setStyleSheet("QLabel { color: gray; font-size: 10px; }");
    hotkeyLayout->addRow("", hotkeyInfo);
    
    m_tabWidget->addTab(hotkeyTab, "Hotkeys");
    
    // === Overlay Tab ===
    QWidget *overlayTab = new QWidget();
    QVBoxLayout *overlayLayout = new QVBoxLayout(overlayTab);
    
    QGroupBox *appearanceGroup = new QGroupBox("Overlay Appearance");
    QFormLayout *appearanceLayout = new QFormLayout(appearanceGroup);
    
    m_overlayOpacity = new QSlider(Qt::Horizontal);
    m_overlayOpacity->setRange(0, 255);
    m_overlayOpacity->setTickInterval(50);
    m_overlayOpacity->setTickPosition(QSlider::TicksBelow);
    QHBoxLayout *opacityLayout = new QHBoxLayout();
    opacityLayout->addWidget(m_overlayOpacity);
    m_opacityValue = new QLabel();
    opacityLayout->addWidget(m_opacityValue);
    appearanceLayout->addRow("Overlay Darkness:", opacityLayout);
    
    m_overlayColor = new QComboBox();
    m_overlayColor->addItems({"Black", "White", "Gray", "Dark Blue"});
    appearanceLayout->addRow("Overlay Color:", m_overlayColor);
    
    m_borderThickness = new QSpinBox();
    m_borderThickness->setRange(1, 5);
    appearanceLayout->addRow("Selection Border Thickness:", m_borderThickness);
    
    m_borderColor = new QComboBox();
    m_borderColor->addItems({"Cyan", "Red", "Green", "Blue", "Yellow"});
    appearanceLayout->addRow("Selection Border Color:", m_borderColor);
    
    overlayLayout->addWidget(appearanceGroup);
    overlayLayout->addStretch();
    m_tabWidget->addTab(overlayTab, "Overlay");
    
    // === Advanced Tab ===
    QWidget *advancedTab = new QWidget();
    QVBoxLayout *advancedLayout = new QVBoxLayout(advancedTab);
    
    QGroupBox *captureOptions = new QGroupBox("Capture Options");
    QVBoxLayout *captureOptionsLayout = new QVBoxLayout(captureOptions);
    m_includeCursor = new QCheckBox("Include mouse cursor in screenshot");
    m_delayCapture = new QCheckBox("Add delay before capture");
    
    QHBoxLayout *delayLayout = new QHBoxLayout();
    m_delaySeconds = new QSpinBox();
    m_delaySeconds->setRange(1, 10);
    m_delaySeconds->setSuffix(" seconds");
    delayLayout->addWidget(m_delaySeconds);
    delayLayout->addStretch();
    
    captureOptionsLayout->addWidget(m_includeCursor);
    captureOptionsLayout->addWidget(m_delayCapture);
    captureOptionsLayout->addLayout(delayLayout);
    advancedLayout->addWidget(captureOptions);
    
    QGroupBox *dimensionsGroup = new QGroupBox("Dimensions");
    QVBoxLayout *dimensionsLayout = new QVBoxLayout(dimensionsGroup);
    m_rememberLastDimensions = new QCheckBox("Remember last used dimensions");
    dimensionsLayout->addWidget(m_rememberLastDimensions);
    advancedLayout->addWidget(dimensionsGroup);
    
    advancedLayout->addStretch();
    m_tabWidget->addTab(advancedTab, "Advanced");
    
    mainLayout->addWidget(m_tabWidget);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_saveButton = new QPushButton("Save");
    m_cancelButton = new QPushButton("Cancel");
    m_resetButton = new QPushButton("Reset to Defaults");
    m_testButton = new QPushButton("Test Capture");
    
    m_saveButton->setDefault(true);
    m_saveButton->setStyleSheet("QPushButton { background-color: #00a8ff; }");
    
    buttonLayout->addWidget(m_resetButton);
    buttonLayout->addWidget(m_testButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_saveButton);
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Connect signals
    connect(m_saveButton, &QPushButton::clicked, this, &SettingsDialog::saveSettings);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_resetButton, &QPushButton::clicked, this, &SettingsDialog::resetToDefaults);
    connect(m_testButton, &QPushButton::clicked, this, &SettingsDialog::testCapture);
    connect(m_browseButton, &QPushButton::clicked, this, &SettingsDialog::browseSaveLocation);
    connect(m_overlayOpacity, &QSlider::valueChanged, this, &SettingsDialog::onOpacityChanged);
    connect(m_imageFormat, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &SettingsDialog::onFormatChanged);
    connect(m_delayCapture, &QCheckBox::toggled, m_delaySeconds, &QSpinBox::setEnabled);
}

void SettingsDialog::loadSettings()
{
    m_startWithSystem->setChecked(m_settings->startWithSystem());
    m_minimizeToTray->setChecked(m_settings->minimizeToTray());
    m_showNotifications->setChecked(m_settings->showNotifications());
    
    Unit defaultUnit = m_settings->defaultUnit();
    m_defaultUnit->setCurrentText(m_converter.unitToString(defaultUnit));
    
    m_saveLocation->setText(m_settings->saveLocation());
    m_autoCopy->setChecked(m_settings->autoCopyToClipboard());
    m_autoSave->setChecked(m_settings->autoSave());
    m_filenamePattern->setText(m_settings->filenamePattern());
    
    int formatIndex = m_settings->imageFormat();
    m_imageFormat->setCurrentIndex(formatIndex);
    m_jpegQuality->setValue(m_settings->jpegQuality());
    onFormatChanged(formatIndex);
    
    m_captureHotkey->setKeySequence(QKeySequence(m_settings->captureHotkey()));
    m_cancelHotkey->setKeySequence(QKeySequence(m_settings->cancelHotkey()));
    
    m_overlayOpacity->setValue(m_settings->overlayOpacity());
    onOpacityChanged(m_settings->overlayOpacity());
    m_overlayColor->setCurrentText(m_settings->overlayColor());
    m_borderThickness->setValue(m_settings->borderThickness());
    m_borderColor->setCurrentText(m_settings->borderColor());
    
    m_includeCursor->setChecked(m_settings->includeCursor());
    m_delayCapture->setChecked(m_settings->delayCapture());
    m_delaySeconds->setValue(m_settings->delaySeconds());
    m_delaySeconds->setEnabled(m_settings->delayCapture());
    m_rememberLastDimensions->setChecked(m_settings->rememberLastDimensions());
}

void SettingsDialog::saveSettings()
{
    m_settings->setStartWithSystem(m_startWithSystem->isChecked());
    m_settings->setMinimizeToTray(m_minimizeToTray->isChecked());
    m_settings->setShowNotifications(m_showNotifications->isChecked());
    
    QString unitStr = m_defaultUnit->currentText();
    m_settings->setDefaultUnit(m_converter.stringToUnit(unitStr));
    
    m_settings->setSaveLocation(m_saveLocation->text());
    m_settings->setAutoCopyToClipboard(m_autoCopy->isChecked());
    m_settings->setAutoSave(m_autoSave->isChecked());
    m_settings->setFilenamePattern(m_filenamePattern->text());
    
    m_settings->setImageFormat(m_imageFormat->currentIndex());
    m_settings->setJpegQuality(m_jpegQuality->value());
    
    m_settings->setCaptureHotkey(m_captureHotkey->keySequence().toString());
    m_settings->setCancelHotkey(m_cancelHotkey->keySequence().toString());
    
    m_settings->setOverlayOpacity(m_overlayOpacity->value());
    m_settings->setOverlayColor(m_overlayColor->currentText());
    m_settings->setBorderThickness(m_borderThickness->value());
    m_settings->setBorderColor(m_borderColor->currentText());
    
    m_settings->setIncludeCursor(m_includeCursor->isChecked());
    m_settings->setDelayCapture(m_delayCapture->isChecked());
    m_settings->setDelaySeconds(m_delaySeconds->value());
    m_settings->setRememberLastDimensions(m_rememberLastDimensions->isChecked());
    
    m_settings->sync();
    
    if (m_startWithSystem->isChecked()) {
        setupSystemStartup(true);
    } else {
        setupSystemStartup(false);
    }
    
    accept();
}

void SettingsDialog::setupSystemStartup(bool enable)
{
#ifdef Q_OS_WINDOWS
    QSettings registry("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                       QSettings::NativeFormat);
    if (enable) {
        registry.setValue("DimSnap", QCoreApplication::applicationFilePath());
    } else {
        registry.remove("DimSnap");
    }
#elif defined(Q_OS_MAC)
    // macOS launchd setup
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
                   << "</dict>\n</plist>\n";
            plist.close();
        }
    } else {
        QFile::remove(plistPath);
    }
#elif defined(Q_OS_LINUX)
    // Linux .desktop file
    QString autostartPath = QDir::homePath() + "/.config/autostart/dimsnap.desktop";
    if (enable) {
        QFile desktop(autostartPath);
        if (desktop.open(QIODevice::WriteOnly)) {
            QTextStream stream(&desktop);
            stream << "[Desktop Entry]\n"
                   << "Type=Application\n"
                   << "Name=DimSnap\n"
                   << "Exec=" << QCoreApplication::applicationFilePath() << "\n"
                   << "Hidden=false\n"
                   << "NoDisplay=false\n"
                   << "X-GNOME-Autostart-enabled=true\n";
            desktop.close();
        }
    } else {
        QFile::remove(autostartPath);
    }
#endif
}

void SettingsDialog::browseSaveLocation()
{
    QString dir = QFileDialog::getExistingDirectory(this, 
        "Select Save Location", m_saveLocation->text());
    if (!dir.isEmpty()) {
        m_saveLocation->setText(dir);
    }
}

void SettingsDialog::resetToDefaults()
{
    m_startWithSystem->setChecked(false);
    m_minimizeToTray->setChecked(true);
    m_showNotifications->setChecked(true);
    
    m_defaultUnit->setCurrentText("Pixels");
    m_saveLocation->setText(
        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/DimSnap");
    m_autoCopy->setChecked(true);
    m_autoSave->setChecked(true);
    m_filenamePattern->setText("DimSnap_yyyy-MM-dd_hh-mm-ss");
    m_imageFormat->setCurrentIndex(0);
    m_jpegQuality->setValue(85);
    
    m_captureHotkey->setKeySequence(QKeySequence("Ctrl+Shift+D"));
    m_cancelHotkey->setKeySequence(QKeySequence("Esc"));
    
    m_overlayOpacity->setValue(150);
    m_overlayColor->setCurrentText("Black");
    m_borderThickness->setValue(2);
    m_borderColor->setCurrentText("Cyan");
    
    m_includeCursor->setChecked(false);
    m_delayCapture->setChecked(false);
    m_delaySeconds->setValue(3);
    m_rememberLastDimensions->setChecked(true);
}

void SettingsDialog::testCapture()
{
    QMessageBox::information(this, "Test Capture", 
        "This would trigger a test capture with current settings.");
}

void SettingsDialog::onOpacityChanged(int value)
{
    m_opacityValue->setText(QString("%1").arg(value));
}

void SettingsDialog::onFormatChanged(int index)
{
    bool isJPEG = (index == 1); // JPEG selected
    m_qualityLabel->setVisible(isJPEG);
    m_jpegQuality->setVisible(isJPEG);
}