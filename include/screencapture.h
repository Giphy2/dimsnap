#ifndef SCREENCAPTURE_H
#define SCREENCAPTURE_H

#include <QObject>
#include <QPixmap>
#include <QRect>
#include <QScreen>
#include <QGuiApplication>
#include <QClipboard>
#include <QDateTime>
#include <QDir>
#include <QStandardPaths>

class ScreenCapture : public QObject
{
    Q_OBJECT

public:
    explicit ScreenCapture(QObject *parent = nullptr);
    ~ScreenCapture();

    static QPixmap captureScreen();
    static QPixmap captureRegion(const QRect &region);
    static bool saveToFile(const QPixmap &pixmap, const QString &filePath = QString());
    static bool copyToClipboard(const QPixmap &pixmap);
    static QString getDefaultSavePath();

signals:
    void captureCompleted(const QPixmap &capture);
    void captureFailed(const QString &error);

};

#endif // SCREENCAPTURE_H