#ifndef SETTINGS_H
#define SETTINGS_H

#include <QObject>
#include <QSettings>
#include <QCoreApplication>
#include "unitconverter.h"

class Settings : public QObject
{
    Q_OBJECT

public:
    static Settings* instance();
    
    // General settings
    bool startWithSystem() const;
    void setStartWithSystem(bool enable);
    
    // Capture settings
    Unit defaultUnit() const;
    void setDefaultUnit(Unit unit);
    
    QString saveLocation() const;
    void setSaveLocation(const QString &path);
    
    bool autoCopyToClipboard() const;
    void setAutoCopyToClipboard(bool enable);
    
    bool autoSave() const;
    void setAutoSave(bool enable);
    
    QString filenamePattern() const;
    void setFilenamePattern(const QString &pattern);
    
    // Hotkey settings
    QString captureHotkey() const;
    void setCaptureHotkey(const QString &hotkey);
    
    // Overlay settings
    int overlayOpacity() const;
    void setOverlayOpacity(int percent);
    
    QString overlayColor() const;
    void setOverlayColor(const QString &colorName);
    
    // Save settings
    void sync();

    bool minimizeToTray() const;
    void setMinimizeToTray(bool enable);

    bool showNotifications() const;
    void setShowNotifications(bool enable);

    int imageFormat() const;  // 0=PNG, 1=JPEG, 2=WebP
    void setImageFormat(int format);

    int jpegQuality() const;
    void setJpegQuality(int quality);

    QString cancelHotkey() const;
    void setCancelHotkey(const QString &hotkey);

    int borderThickness() const;
    void setBorderThickness(int thickness);

    QString borderColor() const;
    void setBorderColor(const QString &color);

    bool includeCursor() const;
    void setIncludeCursor(bool enable);

    bool delayCapture() const;
    void setDelayCapture(bool enable);

    int delaySeconds() const;
    void setDelaySeconds(int seconds);

    bool rememberLastDimensions() const;
    void setRememberLastDimensions(bool enable);

private:
    explicit Settings(QObject *parent = nullptr);
    ~Settings();
    
    static Settings *m_instance;
    QSettings *m_settings;
};

#endif // SETTINGS_H