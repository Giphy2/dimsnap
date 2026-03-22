#include "fixedsizerubberband.h"
#include <QApplication>
#include <QCoreApplication>
#include <QEvent>
#include <algorithm>

FixedSizeRubberBand::FixedSizeRubberBand(QWidget *parent)
    : QWidget(parent)
    , m_dragging(false)
    , m_resizing(false)
    , m_activeHandle(NoHandle)
    , m_baseWidth(0)
    , m_baseHeight(0)
    , m_targetWidth(800)
    , m_targetHeight(600)
    , m_targetUnit(Unit::Pixels)
    , m_pixelWidth(800)
    , m_pixelHeight(600)
    , m_converter(new UnitConverter(this))
    , m_nudgeAmount(1)
    , m_currentScale(1.0)
    , m_infoLabel(new QLabel())
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);
    
    // Start with a reasonable default position
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeo = screen->geometry();
    m_selectionRect = QRect(
        screenGeo.center().x() - m_pixelWidth/2,
        screenGeo.center().y() - m_pixelHeight/2,
        m_pixelWidth,
        m_pixelHeight
    );
    
    setGeometry(m_selectionRect);
    
    m_infoLabel->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    m_infoLabel->setAttribute(Qt::WA_TranslucentBackground);
    m_infoLabel->setAttribute(Qt::WA_ShowWithoutActivating);
    m_infoLabel->setStyleSheet("background-color: rgba(0, 0, 0, 200); color: white; padding: 4px; border-radius: 4px;");
    m_infoLabel->setAlignment(Qt::AlignCenter);
    QFont fontInfo("Arial", 9);
    m_infoLabel->setFont(fontInfo);
    
    // Enable keyboard focus for arrow keys
    setFocusPolicy(Qt::StrongFocus);
}

FixedSizeRubberBand::~FixedSizeRubberBand()
{
    delete m_infoLabel;
}

void FixedSizeRubberBand::setDimensions(double width, double height, Unit unit)
{
    m_targetWidth = width;
    m_targetHeight = height;
    m_targetUnit = unit;
    m_currentScale = 1.0;
    
    updatePixelDimensions();
}

void FixedSizeRubberBand::setUnit(Unit unit)
{
    m_targetUnit = unit;
    m_currentScale = 1.0;
    updatePixelDimensions();
}

void FixedSizeRubberBand::updatePixelDimensions()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    
    // Convert target dimensions to pixels
    if (m_targetUnit == Unit::Pixels) {
        m_pixelWidth = static_cast<int>(m_targetWidth);
        m_pixelHeight = static_cast<int>(m_targetHeight);
    } else {
        // Convert from physical units to pixels
        m_pixelWidth = static_cast<int>(m_converter->convertFromMillimeters(
            m_targetWidth, screen));
        m_pixelHeight = static_cast<int>(m_converter->convertFromMillimeters(
            m_targetHeight, screen));
    }
    
    // Ensure minimum size
    m_pixelWidth = qMax(10, m_pixelWidth);
    m_pixelHeight = qMax(10, m_pixelHeight);
    
    // Update selection rect while keeping center position
    QPoint center = m_selectionRect.center();
    m_selectionRect = QRect(
        center.x() - m_pixelWidth/2,
        center.y() - m_pixelHeight/2,
        m_pixelWidth,
        m_pixelHeight
    );
    
    setGeometry(m_selectionRect);
    updateInfoLabelPosition();
    update();
}

void FixedSizeRubberBand::show()
{
    QWidget::show();
    m_infoLabel->show();
    updateInfoLabelPosition();
    setFocus();
}

void FixedSizeRubberBand::hide()
{
    m_dragging = false;
    m_infoLabel->hide();
    QWidget::hide();
}

void FixedSizeRubberBand::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw drag handles at corners
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 168, 255, 200));
    
    int handleSize = 8;
    // Top-left
    painter.drawRect(0, 0, handleSize, handleSize);
    // Top-right
    painter.drawRect(width() - handleSize, 0, handleSize, handleSize);
    // Bottom-left
    painter.drawRect(0, height() - handleSize, handleSize, handleSize);
    // Bottom-right
    painter.drawRect(width() - handleSize, height() - handleSize, handleSize, handleSize);
}

void FixedSizeRubberBand::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        ResizeHandle handle = getResizeHandle(event->pos());
        if (handle == NoHandle) {
            m_dragging = true;
            m_resizing = false;
            m_dragStartPos = event->globalPosition().toPoint();
            m_rectDragStartPos = m_selectionRect.topLeft();
        } else {
            m_dragging = false;
            m_resizing = true;
            m_activeHandle = handle;
            m_dragStartPos = event->globalPosition().toPoint();
            m_rectDragStartPos = m_selectionRect.topLeft();
            m_baseWidth = m_selectionRect.width();
            m_baseHeight = m_selectionRect.height();
            
            switch (handle) {
                case TopLeft: m_anchorPoint = QPointF(1.0, 1.0); break;
                case Top: m_anchorPoint = QPointF(0.5, 1.0); break;
                case TopRight: m_anchorPoint = QPointF(0.0, 1.0); break;
                case Left: m_anchorPoint = QPointF(1.0, 0.5); break;
                case Right: m_anchorPoint = QPointF(0.0, 0.5); break;
                case BottomLeft: m_anchorPoint = QPointF(1.0, 0.0); break;
                case Bottom: m_anchorPoint = QPointF(0.5, 0.0); break;
                case BottomRight: m_anchorPoint = QPointF(0.0, 0.0); break;
                default: m_anchorPoint = QPointF(0.5, 0.5); break;
            }
        }
        event->accept();
    }
}

void FixedSizeRubberBand::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_dragging && !m_resizing) {
        ResizeHandle handle = getResizeHandle(event->pos());
        updateCursor(handle);
        event->accept();
        return;
    }

    if (m_dragging) {
        QPoint delta = event->globalPosition().toPoint() - m_dragStartPos;
        updatePosition(delta);
        event->accept();
    } else if (m_resizing) {
        QPoint delta = event->globalPosition().toPoint() - m_dragStartPos;
        double scaleDelta = 0.0;
        
        switch (m_activeHandle) {
            case Right:
            case BottomRight:
                scaleDelta = static_cast<double>(m_baseWidth + delta.x()) / m_baseWidth;
                break;
            case Bottom:
            case BottomLeft:
                scaleDelta = static_cast<double>(m_baseHeight + delta.y()) / m_baseHeight;
                break;
            case Left:
            case TopLeft:
                scaleDelta = static_cast<double>(m_baseWidth - delta.x()) / m_baseWidth;
                break;
            case Top:
            case TopRight:
                scaleDelta = static_cast<double>(m_baseHeight - delta.y()) / m_baseHeight;
                break;
            default:
                break;
        }
        
        if (scaleDelta > 0.05) {
            int newWidth = m_baseWidth * scaleDelta;
            int newHeight = m_baseHeight * scaleDelta;
            
            newWidth = std::clamp(newWidth, 50, 4000);
            newHeight = std::clamp(newHeight, 50, 4000);
            
            QPointF absoluteAnchor(
                m_rectDragStartPos.x() + m_baseWidth * m_anchorPoint.x(),
                m_rectDragStartPos.y() + m_baseHeight * m_anchorPoint.y()
            );
            
            QRect newRect(
                absoluteAnchor.x() - newWidth * m_anchorPoint.x(),
                absoluteAnchor.y() - newHeight * m_anchorPoint.y(),
                newWidth,
                newHeight
            );
            
            m_pixelWidth = newWidth;
            m_pixelHeight = newHeight;
            m_selectionRect = newRect;
            
            if (m_targetUnit == Unit::Pixels) {
                m_currentScale = static_cast<double>(m_pixelWidth) / (m_targetWidth == 0 ? 1 : m_targetWidth);
            } else {
                QScreen *screen = QGuiApplication::primaryScreen();
                int logicalWidth = m_converter->convertFromMillimeters(m_targetWidth, screen);
                m_currentScale = static_cast<double>(m_pixelWidth) / qMax(1, logicalWidth);
            }
            
            setGeometry(m_selectionRect);
            updateInfoLabelPosition();
            update();
        }
        event->accept();
    }
}

void FixedSizeRubberBand::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (m_dragging) {
            m_dragging = false;
            snapToEdge();
        } else if (m_resizing) {
            m_resizing = false;
            snapToEdge();
        }
        event->accept();
    }
}

void FixedSizeRubberBand::keyPressEvent(QKeyEvent *event)
{
    int dx = 0, dy = 0;

    // In precision mode, the fixed widget has focus; forward F3 to the overlay.
    if (event->key() == Qt::Key_F3) {
        if (parent()) {
            QCoreApplication::postEvent(
                parent(),
                new QKeyEvent(QEvent::KeyPress, Qt::Key_F3, Qt::NoModifier));
        }
        event->accept();
        return;
    }
    
    // Nudge with arrow keys
    if (event->key() == Qt::Key_Left) dx = -m_nudgeAmount;
    else if (event->key() == Qt::Key_Right) dx = m_nudgeAmount;
    else if (event->key() == Qt::Key_Up) dy = -m_nudgeAmount;
    else if (event->key() == Qt::Key_Down) dy = m_nudgeAmount;
    
    // Hold Shift for larger nudge
    if (event->modifiers() & Qt::ShiftModifier) {
        dx *= 10;
        dy *= 10;
    }
    
    if (dx != 0 || dy != 0) {
        updatePosition(QPoint(dx, dy));
        event->accept();
    }
}

void FixedSizeRubberBand::updatePosition(const QPoint &delta)
{
    QPoint newPos = m_rectDragStartPos + delta;
    
    // Keep within screen bounds
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeo = screen->geometry();
    
    newPos.setX(qBound(screenGeo.left(), newPos.x(), 
                      screenGeo.right() - m_selectionRect.width()));
    newPos.setY(qBound(screenGeo.top(), newPos.y(), 
                      screenGeo.bottom() - m_selectionRect.height()));
    
    m_selectionRect.moveTo(newPos);
    setGeometry(m_selectionRect);
    updateInfoLabelPosition();
}

void FixedSizeRubberBand::snapToEdge()
{
    // Optional: Add logic to snap to screen edges or other windows
    // For now, just ensure we're within bounds
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeo = screen->geometry();
    
    QPoint pos = m_selectionRect.topLeft();
    
    // Snap to edges if within 10 pixels
    if (abs(pos.x() - screenGeo.left()) < 10)
        pos.setX(screenGeo.left());
    if (abs(pos.x() + m_selectionRect.width() - screenGeo.right()) < 10)
        pos.setX(screenGeo.right() - m_selectionRect.width());
    if (abs(pos.y() - screenGeo.top()) < 10)
        pos.setY(screenGeo.top());
    if (abs(pos.y() + m_selectionRect.height() - screenGeo.bottom()) < 10)
        pos.setY(screenGeo.bottom() - m_selectionRect.height());
    
    m_selectionRect.moveTo(pos);
    setGeometry(m_selectionRect);
    updateInfoLabelPosition();
}

void FixedSizeRubberBand::updateInfoLabelPosition()
{
    if (!m_infoLabel || isHidden()) return;
    
    QString dimText;
    if (m_targetUnit == Unit::Pixels) {
        dimText = QString("%1 × %2 px")
            .arg(m_pixelWidth)
            .arg(m_pixelHeight);
    } else {
        dimText = QString("%1 × %2 %3")
            .arg(m_targetWidth, 0, 'f', 2)
            .arg(m_targetHeight, 0, 'f', 2)
            .arg(m_converter->unitToString(m_targetUnit));
    }
    
    dimText += " (fixed)";
    if (m_currentScale != 1.0) {
        dimText += QString(" | Zoom: %1%").arg(int(m_currentScale * 100));
    }
    
    QString fullText = dimText + "\nDrag to position • ↑↓←→ to nudge • Esc to cancel";
    m_infoLabel->setText(fullText);
    
    m_infoLabel->adjustSize();
    QRect r = m_selectionRect;
    int x = r.center().x() - m_infoLabel->width() / 2;
    int y = r.top() - m_infoLabel->height() - 8;
    
    if (y < 0) {
        y = r.bottom() + 8;
    }
    m_infoLabel->move(x, y);
}

void FixedSizeRubberBand::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        int delta = event->angleDelta().y();
        double scaleFactor = (delta > 0) ? 1.1 : 0.9;
        
        m_currentScale *= scaleFactor;
        resizeWithScale(scaleFactor);
        
        event->accept();
    } else {
        QWidget::wheelEvent(event);
    }
}

void FixedSizeRubberBand::resizeWithScale(double scale)
{
    QRect r = geometry();

    int newWidth = r.width() * scale;
    int newHeight = r.height() * scale;

    newWidth = std::clamp(newWidth, 50, 2000);
    newHeight = std::clamp(newHeight, 50, 2000);

    // Keep center fixed
    QPoint center = r.center();

    QRect newRect(
        center.x() - newWidth / 2,
        center.y() - newHeight / 2,
        newWidth,
        newHeight
    );

    m_pixelWidth = newWidth;
    m_pixelHeight = newHeight;
    m_selectionRect = newRect;

    QPropertyAnimation *anim = new QPropertyAnimation(this, "geometry");
    anim->setDuration(100);
    anim->setEndValue(newRect);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    
    m_infoLabel->adjustSize();
    int labelX = newRect.center().x() - m_infoLabel->width() / 2;
    int labelY = newRect.top() - m_infoLabel->height() - 8;
    if (labelY < 0) labelY = newRect.bottom() + 8;
    
    QPropertyAnimation *anim2 = new QPropertyAnimation(m_infoLabel, "pos");
    anim2->setDuration(100);
    anim2->setEndValue(QPoint(labelX, labelY));
    anim2->start(QAbstractAnimation::DeleteWhenStopped);
    
    update();
}

FixedSizeRubberBand::ResizeHandle FixedSizeRubberBand::getResizeHandle(const QPoint &pos) const
{
    const int margin = 12;
    QRect r = rect();
    
    bool left = pos.x() <= margin;
    bool right = pos.x() >= r.width() - margin;
    bool top = pos.y() <= margin;
    bool bottom = pos.y() >= r.height() - margin;
    
    if (top && left) return TopLeft;
    if (top && right) return TopRight;
    if (bottom && left) return BottomLeft;
    if (bottom && right) return BottomRight;
    
    if (top) return Top;
    if (bottom) return Bottom;
    if (left) return Left;
    if (right) return Right;
    
    return NoHandle;
}

void FixedSizeRubberBand::updateCursor(ResizeHandle handle)
{
    switch (handle) {
        case TopLeft:
        case BottomRight:
            setCursor(Qt::SizeFDiagCursor);
            break;
        case TopRight:
        case BottomLeft:
            setCursor(Qt::SizeBDiagCursor);
            break;
        case Left:
        case Right:
            setCursor(Qt::SizeHorCursor);
            break;
        case Top:
        case Bottom:
            setCursor(Qt::SizeVerCursor);
            break;
        case NoHandle:
        default:
            setCursor(Qt::SizeAllCursor);
            break;
    }
}