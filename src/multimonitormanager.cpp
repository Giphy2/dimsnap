#include "multimonitormanager.h"
#include <QDebug>

MultiMonitorManager::MultiMonitorManager(QObject *parent)
    : QObject(parent)
{
    updateMonitors();
    
    // Connect to screen signals
    connect(qApp, &QGuiApplication::screenAdded, this, [this](QScreen *screen) {
        Q_UNUSED(screen);
        updateMonitors();
    });
    
    connect(qApp, &QGuiApplication::screenRemoved, this, [this](QScreen *screen) {
        Q_UNUSED(screen);
        updateMonitors();
    });
}

MultiMonitorManager::~MultiMonitorManager()
{
}

void MultiMonitorManager::updateMonitors()
{
    m_monitors.clear();
    
    const QList<QScreen*> screens = QGuiApplication::screens();
    for (int i = 0; i < screens.size(); ++i) {
        QScreen *screen = screens[i];
        
        MonitorInfo info;
        info.name = screen->name();
        info.geometry = screen->geometry();
        info.isPrimary = (screen == QGuiApplication::primaryScreen());
        info.index = i;
        
        // Calculate DPI
        QSizeF physicalSize = screen->physicalSize();
        QSize logicalSize = screen->size();
        if (!physicalSize.isEmpty() && !logicalSize.isEmpty()) {
            double widthInches = physicalSize.width() / 25.4;
            info.dpi = logicalSize.width() / widthInches;
        } else {
            info.dpi = 96.0; // Fallback
        }
        
        m_monitors.append(info);
    }
    
    qDebug() << "Updated monitors:" << m_monitors.size();
}

QList<MultiMonitorManager::MonitorInfo> MultiMonitorManager::getAllMonitors() const
{
    return m_monitors;
}

QRect MultiMonitorManager::getVirtualDesktopGeometry() const
{
    QRect virtualGeometry;
    for (const MonitorInfo &monitor : m_monitors) {
        virtualGeometry = virtualGeometry.united(monitor.geometry);
    }
    return virtualGeometry;
}

MultiMonitorManager::MonitorInfo MultiMonitorManager::getMonitorAt(const QPoint &point) const
{
    for (const MonitorInfo &monitor : m_monitors) {
        if (monitor.geometry.contains(point)) {
            return monitor;
        }
    }
    return getPrimaryMonitor();
}

MultiMonitorManager::MonitorInfo MultiMonitorManager::getMonitor(int index) const
{
    if (index >= 0 && index < m_monitors.size()) {
        return m_monitors[index];
    }
    return getPrimaryMonitor();
}

MultiMonitorManager::MonitorInfo MultiMonitorManager::getPrimaryMonitor() const
{
    for (const MonitorInfo &monitor : m_monitors) {
        if (monitor.isPrimary) {
            return monitor;
        }
    }
    
    // Fallback to first monitor if no primary found
    if (!m_monitors.isEmpty()) {
        return m_monitors.first();
    }
    
    // Return empty info as last resort
    MonitorInfo empty;
    empty.dpi = 96.0;
    return empty;
}

qreal MultiMonitorManager::getDPIAt(const QPoint &point) const
{
    MonitorInfo monitor = getMonitorAt(point);
    return monitor.dpi;
}
