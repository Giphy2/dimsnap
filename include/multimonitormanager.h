#ifndef MULTIMONITORMANAGER_H
#define MULTIMONITORMANAGER_H

#include <QObject>
#include <QScreen>
#include <QGuiApplication>
#include <QRect>
#include <QList>

class MultiMonitorManager : public QObject
{
    Q_OBJECT

public:
    explicit MultiMonitorManager(QObject *parent = nullptr);
    ~MultiMonitorManager();

    struct MonitorInfo {
        QString name;
        QRect geometry;
        qreal dpi;
        bool isPrimary;
        int index;
    };

    // Get all monitors
    QList<MonitorInfo> getAllMonitors() const;
    
    // Get virtual desktop geometry (all monitors combined)
    QRect getVirtualDesktopGeometry() const;
    
    // Get monitor containing a point
    MonitorInfo getMonitorAt(const QPoint &point) const;
    
    // Get monitor by index
    MonitorInfo getMonitor(int index) const;
    
    // Get primary monitor
    MonitorInfo getPrimaryMonitor() const;
    
    // Get current screen DPI (respecting monitor)
    qreal getDPIAt(const QPoint &point) const;

signals:
    void monitorAdded(const MonitorInfo &monitor);
    void monitorRemoved(const MonitorInfo &monitor);
    void monitorChanged(const MonitorInfo &monitor);

private:
    void updateMonitors();
    QList<MonitorInfo> m_monitors;
};

#endif // MULTIMONITORMANAGER_H
