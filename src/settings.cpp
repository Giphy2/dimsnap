#include "settings.h"

#include <QStandardPaths>

Settings* Settings::m_instance = nullptr;

Settings::Settings(QObject *parent)
    : QObject(parent)
{
    m_settings = new QSettings("DimSnap", "DimSnap", this);
}

Settings::~Settings()
{
}

Settings* Settings::instance()
{
    if (!m_instance) {
        m_instance = new Settings();
    }
    return m_instance;
}

bool Settings::startWithSystem() const
{
    return m_settings->value("General/StartWithSystem", false).toBool();
}

void Settings::setStartWithSystem(bool enable)
{
    m_settings->setValue("General/StartWithSystem", enable);
}

Unit Settings::defaultUnit() const
{
    QString unitStr = m_settings->value("Capture/DefaultUnit", "Pixels").toString();
    UnitConverter converter;
    return converter.stringToUnit(unitStr);
}

void Settings::setDefaultUnit(Unit unit)
{
    UnitConverter converter;
    m_settings->setValue("Capture/DefaultUnit", converter.unitToString(unit));
}

QString Settings::saveLocation() const
{
    return m_settings->value("Capture/SaveLocation", 
        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/DimSnap").toString();
}

void Settings::setSaveLocation(const QString &path)
{
    m_settings->setValue("Capture/SaveLocation", path);
}

bool Settings::autoCopyToClipboard() const
{
    return m_settings->value("Capture/AutoCopyToClipboard", true).toBool();
}

void Settings::setAutoCopyToClipboard(bool enable)
{
    m_settings->setValue("Capture/AutoCopyToClipboard", enable);
}

bool Settings::autoSave() const
{
    return m_settings->value("Capture/AutoSave", true).toBool();
}

void Settings::setAutoSave(bool enable)
{
    m_settings->setValue("Capture/AutoSave", enable);
}

QString Settings::filenamePattern() const
{
    return m_settings->value("Capture/FilenamePattern", "DimSnap_yyyy-MM-dd_hh-mm-ss").toString();
}

void Settings::setFilenamePattern(const QString &pattern)
{
    m_settings->setValue("Capture/FilenamePattern", pattern);
}

QString Settings::captureHotkey() const
{
    return m_settings->value("Hotkeys/Capture", "Ctrl+Shift+D").toString();
}

void Settings::setCaptureHotkey(const QString &hotkey)
{
    m_settings->setValue("Hotkeys/Capture", hotkey);
}

int Settings::overlayOpacity() const
{
    return m_settings->value("Overlay/Opacity", 150).toInt();
}

void Settings::setOverlayOpacity(int percent)
{
    m_settings->setValue("Overlay/Opacity", qBound(0, percent, 255));
}

QString Settings::overlayColor() const
{
    return m_settings->value("Overlay/Color", "black").toString();
}

void Settings::setOverlayColor(const QString &colorName)
{
    m_settings->setValue("Overlay/Color", colorName);
}

void Settings::sync()
{
    m_settings->sync();
}

bool Settings::minimizeToTray() const { return m_settings->value("General/MinimizeToTray", true).toBool(); }
void Settings::setMinimizeToTray(bool enable) { m_settings->setValue("General/MinimizeToTray", enable); }

bool Settings::showNotifications() const { return m_settings->value("General/ShowNotifications", true).toBool(); }
void Settings::setShowNotifications(bool enable) { m_settings->setValue("General/ShowNotifications", enable); }

int Settings::imageFormat() const { return m_settings->value("Capture/ImageFormat", 0).toInt(); }
void Settings::setImageFormat(int format) { m_settings->setValue("Capture/ImageFormat", format); }

int Settings::jpegQuality() const { return m_settings->value("Capture/JpegQuality", 85).toInt(); }
void Settings::setJpegQuality(int quality) { m_settings->setValue("Capture/JpegQuality", quality); }

QString Settings::cancelHotkey() const { return m_settings->value("Hotkeys/Cancel", "Esc").toString(); }
void Settings::setCancelHotkey(const QString &hotkey) { m_settings->setValue("Hotkeys/Cancel", hotkey); }

int Settings::borderThickness() const { return m_settings->value("Overlay/BorderThickness", 2).toInt(); }
void Settings::setBorderThickness(int thickness) { m_settings->setValue("Overlay/BorderThickness", thickness); }

QString Settings::borderColor() const { return m_settings->value("Overlay/BorderColor", "Cyan").toString(); }
void Settings::setBorderColor(const QString &color) { m_settings->setValue("Overlay/BorderColor", color); }

bool Settings::includeCursor() const { return m_settings->value("Capture/IncludeCursor", false).toBool(); }
void Settings::setIncludeCursor(bool enable) { m_settings->setValue("Capture/IncludeCursor", enable); }

bool Settings::delayCapture() const { return m_settings->value("Capture/DelayCapture", false).toBool(); }
void Settings::setDelayCapture(bool enable) { m_settings->setValue("Capture/DelayCapture", enable); }

int Settings::delaySeconds() const { return m_settings->value("Capture/DelaySeconds", 3).toInt(); }
void Settings::setDelaySeconds(int seconds) { m_settings->setValue("Capture/DelaySeconds", seconds); }

bool Settings::rememberLastDimensions() const { return m_settings->value("Capture/RememberLastDimensions", true).toBool(); }
void Settings::setRememberLastDimensions(bool enable) { m_settings->setValue("Capture/RememberLastDimensions", enable); }