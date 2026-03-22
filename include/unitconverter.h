#ifndef UNITCONVERTER_H
#define UNITCONVERTER_H

#include <QObject>
#include <QScreen>
#include <QGuiApplication>
#include <QDebug>

enum class Unit {
    Pixels,
    Millimeters,
    Inches,
    Centimeters
};

class UnitConverter : public QObject
{
    Q_OBJECT

public:
    explicit UnitConverter(QObject *parent = nullptr);
    ~UnitConverter();

    // DPI detection
    double getScreenDPI(QScreen *screen = nullptr);
    double getHorizontalDPI(QScreen *screen = nullptr);
    double getVerticalDPI(QScreen *screen = nullptr);
    
    // Conversion methods
    double convertToMillimeters(double pixels, QScreen *screen = nullptr);
    double convertToInches(double pixels, QScreen *screen = nullptr);
    double convertToCentimeters(double pixels, QScreen *screen = nullptr);
    double convertFromMillimeters(double mm, QScreen *screen = nullptr);
    double convertFromInches(double inches, QScreen *screen = nullptr);
    
    // Formatting methods
    QString formatDimension(double width, double height, Unit unit, QScreen *screen = nullptr);
    QString unitToString(Unit unit);
    Unit stringToUnit(const QString &str);
    
    // Get all available units
    QList<Unit> getAvailableUnits() const;

private:
    double calculateDPI(QScreen *screen, bool horizontal = true);
    double m_cachedDPI;
    QScreen *m_lastScreen;
};

#endif // UNITCONVERTER_H