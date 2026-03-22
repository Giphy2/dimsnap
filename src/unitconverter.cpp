#include "unitconverter.h"
#include <cmath>

UnitConverter::UnitConverter(QObject *parent)
    : QObject(parent)
    , m_cachedDPI(-1)
    , m_lastScreen(nullptr)
{
}

UnitConverter::~UnitConverter()
{
}

double UnitConverter::getScreenDPI(QScreen *screen)
{
    return calculateDPI(screen, true); // Use horizontal DPI as standard
}

double UnitConverter::getHorizontalDPI(QScreen *screen)
{
    return calculateDPI(screen, true);
}

double UnitConverter::getVerticalDPI(QScreen *screen)
{
    return calculateDPI(screen, false);
}

double UnitConverter::calculateDPI(QScreen *screen, bool horizontal)
{
    if (!screen) {
        screen = QGuiApplication::primaryScreen();
        if (!screen) {
            qWarning() << "No screen available, using default DPI (96)";
            return 96.0; // Default Windows DPI
        }
    }
    
    // Cache DPI per screen to avoid recalculating
    if (m_lastScreen != screen) {
        m_cachedDPI = -1;
        m_lastScreen = screen;
    }
    
    if (m_cachedDPI > 0) {
        return m_cachedDPI;
    }
    
    // Get physical size in millimeters
    QSizeF physicalSize = screen->physicalSize();
    QSize logicalSize = screen->size();
    
    if (physicalSize.isEmpty() || logicalSize.isEmpty()) {
        qWarning() << "Could not get screen physical size, using fallback";
        return 96.0;
    }
    
    // Convert physical size from mm to inches
    double widthInches = physicalSize.width() / 25.4;
    double heightInches = physicalSize.height() / 25.4;
    
    // Calculate DPI
    double dpi;
    if (horizontal) {
        dpi = logicalSize.width() / widthInches;
    } else {
        dpi = logicalSize.height() / heightInches;
    }
    
    // Round to 2 decimal places for cleaner display
    dpi = std::round(dpi * 100) / 100;
    
    m_cachedDPI = dpi;
    qDebug() << "Detected DPI:" << dpi << "for screen:" << screen->name();
    
    return dpi;
}

double UnitConverter::convertToMillimeters(double pixels, QScreen *screen)
{
    double dpi = getScreenDPI(screen);
    return (pixels / dpi) * 25.4;
}

double UnitConverter::convertToInches(double pixels, QScreen *screen)
{
    double dpi = getScreenDPI(screen);
    return pixels / dpi;
}

double UnitConverter::convertToCentimeters(double pixels, QScreen *screen)
{
    double dpi = getScreenDPI(screen);
    return (pixels / dpi) * 2.54;
}

double UnitConverter::convertFromMillimeters(double mm, QScreen *screen)
{
    double dpi = getScreenDPI(screen);
    return (mm / 25.4) * dpi;
}

double UnitConverter::convertFromInches(double inches, QScreen *screen)
{
    double dpi = getScreenDPI(screen);
    return inches * dpi;
}

QString UnitConverter::formatDimension(double width, double height, Unit unit, QScreen *screen)
{
    double w = width, h = height;
    QString unitStr;
    
    switch (unit) {
        case Unit::Pixels:
            // No conversion needed
            unitStr = "px";
            break;
            
        case Unit::Millimeters:
            w = convertToMillimeters(width, screen);
            h = convertToMillimeters(height, screen);
            unitStr = "mm";
            break;
            
        case Unit::Inches:
            w = convertToInches(width, screen);
            h = convertToInches(height, screen);
            unitStr = "in";
            break;
            
        case Unit::Centimeters:
            w = convertToCentimeters(width, screen);
            h = convertToCentimeters(height, screen);
            unitStr = "cm";
            break;
    }
    
    // Round to 2 decimal places for physical units
    if (unit != Unit::Pixels) {
        w = std::round(w * 100) / 100;
        h = std::round(h * 100) / 100;
    }
    
    return QString("%1 × %2 %3").arg(w).arg(h).arg(unitStr);
}

QString UnitConverter::unitToString(Unit unit)
{
    switch (unit) {
        case Unit::Pixels: return "Pixels";
        case Unit::Millimeters: return "Millimeters";
        case Unit::Inches: return "Inches";
        case Unit::Centimeters: return "Centimeters";
        default: return "Pixels";
    }
}

Unit UnitConverter::stringToUnit(const QString &str)
{
    if (str.contains("Pixel", Qt::CaseInsensitive)) return Unit::Pixels;
    if (str.contains("Millimeter", Qt::CaseInsensitive)) return Unit::Millimeters;
    if (str.contains("Inch", Qt::CaseInsensitive)) return Unit::Inches;
    if (str.contains("Centimeter", Qt::CaseInsensitive)) return Unit::Centimeters;
    return Unit::Pixels;
}

QList<Unit> UnitConverter::getAvailableUnits() const
{
    return {Unit::Pixels, Unit::Millimeters, Unit::Inches, Unit::Centimeters};
}