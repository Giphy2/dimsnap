#ifndef CAPTUREOVERLAY_H
#define CAPTUREOVERLAY_H

#include <QWidget>
#include <QRubberBand>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QScreen>
#include <QApplication>

#include "modeselector.h"
#include <unitconverter.h>
#include <unitselector.h>
#include <settings.h>
#include <fixedsizerubberband.h>

class SelectionRubberBand;

class CaptureOverlay : public QWidget
{
    Q_OBJECT

public:
    explicit CaptureOverlay(QWidget *parent = nullptr,
                            ModeSelector::CaptureMode mode = ModeSelector::FreeDrawMode,
                            double precisionWidth = 0.0,
                            double precisionHeight = 0.0,
                            Unit precisionUnit = Unit::Pixels);
    ~CaptureOverlay();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void captureSelection();
    void cancelCapture();
    void onUnitChanged(Unit newUnit);
    
private:
    void setupOverlay();
    void setupPrecisionMode();
    void setupFreeDrawMode();
    void drawInfoText(QPainter &painter);
    QPixmap grabScreen();
    void showNotification(const QString &message);
    
    QPoint m_startPoint;
    QPoint m_endPoint;
    bool m_selecting;
    ModeSelector::CaptureMode m_mode;
    SelectionRubberBand *m_rubberBand;
    QPixmap m_originalScreen;
    UnitConverter *m_unitConverter;
    UnitSelector *m_unitSelector;
    Unit m_currentUnit;
    Settings *m_settings;
    FixedSizeRubberBand *m_fixedRubberBand;
    double m_precisionWidth;
    double m_precisionHeight;
    Unit m_precisionUnit;
    
};

#endif // CAPTUREOVERLAY_H