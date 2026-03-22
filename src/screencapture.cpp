#include "screencapture.h"
#include <QDebug>

ScreenCapture::ScreenCapture(QObject *parent)
    : QObject(parent)
{
}

ScreenCapture::~ScreenCapture()
{
}

QPixmap ScreenCapture::captureScreen()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) {
        qWarning() << "No primary screen found";
        return QPixmap();
    }
    
    return screen->grabWindow(0); // 0 captures whole virtual desktop
}

QPixmap ScreenCapture::captureRegion(const QRect &region)
{
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) {
        qWarning() << "No primary screen found";
        return QPixmap();
    }
    
    return screen->grabWindow(0, region.x(), region.y(), region.width(), region.height());
}

bool ScreenCapture::saveToFile(const QPixmap &pixmap, const QString &filePath)
{
    QString savePath = filePath;
    
    if (savePath.isEmpty()) {
        savePath = getDefaultSavePath();
    }
    
    bool success = pixmap.save(savePath, "PNG");
    
    if (success) {
        qDebug() << "Screenshot saved to:" << savePath;
    } else {
        qWarning() << "Failed to save screenshot to:" << savePath;
    }
    
    return success;
}

bool ScreenCapture::copyToClipboard(const QPixmap &pixmap)
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    if (!clipboard) {
        qWarning() << "No clipboard available";
        return false;
    }
    
    clipboard->setPixmap(pixmap);
    return true;
}

QString ScreenCapture::getDefaultSavePath()
{
    QString picturesDir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    
    // Create DimSnap directory if it doesn't exist
    QString dimsnapDir = picturesDir + "/DimSnap";
    QDir dir(dimsnapDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    // Generate filename with timestamp
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss");
    QString filename = QString("DimSnap_%1.png").arg(timestamp);
    
    return dimsnapDir + "/" + filename;
}