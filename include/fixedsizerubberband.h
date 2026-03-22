#ifndef FIXEDSIZERUBBERBAND_H
#define FIXEDSIZERUBBERBAND_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QKeyEvent>
#include <QFont>
#include <QFontMetrics>
#include <QScreen>
#include <QGuiApplication>
#include <QPropertyAnimation>
#include <QLabel>
#include "unitconverter.h"

class FixedSizeRubberBand : public QWidget
{
    Q_OBJECT

public:
    explicit FixedSizeRubberBand(QWidget *parent = nullptr);
    ~FixedSizeRubberBand();

    void setDimensions(double width, double height, Unit unit);
    void setUnit(Unit unit);
    QRect getSelectionRect() const { return m_selectionRect; }
    
    void show();
    void hide();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void updatePixelDimensions();
    void updatePosition(const QPoint &delta);
    void resizeWithScale(double scale);
    void snapToEdge();
    void updateInfoLabelPosition();
    
    enum ResizeHandle {
        NoHandle,
        TopLeft,
        Top,
        TopRight,
        Left,
        Right,
        BottomLeft,
        Bottom,
        BottomRight
    };
    
    ResizeHandle getResizeHandle(const QPoint &pos) const;
    void updateCursor(ResizeHandle handle);
    
    QRect m_selectionRect;
    QPoint m_dragStartPos;
    QPoint m_rectDragStartPos;
    bool m_dragging;
    
    bool m_resizing;
    ResizeHandle m_activeHandle;
    QPointF m_anchorPoint;
    int m_baseWidth;
    int m_baseHeight;
    
    double m_targetWidth;
    double m_targetHeight;
    Unit m_targetUnit;
    
    int m_pixelWidth;
    int m_pixelHeight;
    
    UnitConverter *m_converter;
    
    // For nudge with arrow keys
    int m_nudgeAmount;
    
    double m_currentScale;
    QLabel *m_infoLabel;
};

#endif // FIXEDSIZERUBBERBAND_H