#include "selectionrubberband.h"
#include <QStyleOption>
#include <QDebug>

SelectionRubberBand::SelectionRubberBand(Shape shape, QWidget *parent)
    : QRubberBand(shape, parent)
    , m_width(0)
    , m_height(0)
    , m_unit("px")
{
    // Set some initial properties
    setAttribute(Qt::WA_TranslucentBackground);
}

SelectionRubberBand::~SelectionRubberBand()
{
}

void SelectionRubberBand::setGeometry(const QRect &rect)
{
    QRubberBand::setGeometry(rect);
    setDimensions(rect.width(), rect.height());
}

void SelectionRubberBand::setDimensions(int width, int height)
{
    m_width = width;
    m_height = height;
    updateDimensionsText();
    update(); // Trigger repaint
}

void SelectionRubberBand::setUnit(const QString &unit)
{
    m_unit = unit;
    updateDimensionsText();
    update();
}

void SelectionRubberBand::updateDimensionsText()
{
    // Now m_unit contains "Pixels", "Millimeters", etc.
    // The actual conversion happens in CaptureOverlay, we just display
    
    m_dimensionsText = QString("%1 × %2 %3")
        .arg(m_width)
        .arg(m_height)
        .arg(m_unit);
    
    // Calculate text rectangle (positioned at top-left of selection)
    QFont font("Arial", 10, QFont::Bold);
    QFontMetrics fm(font);
    QSize textSize = fm.size(Qt::TextSingleLine, m_dimensionsText);
    
    // Add padding
    textSize += QSize(10, 6);
    
    // Position text at top-left of selection
    QRect geometry = QRubberBand::geometry();
    m_textRect = QRect(
        geometry.x() + 5,
        geometry.y() + 5,
        textSize.width(),
        textSize.height()
    );
}

void SelectionRubberBand::paintEvent(QPaintEvent *event)
{
    // First, let the rubber band draw itself
    QRubberBand::paintEvent(event);
    
    // Now draw our custom dimensions overlay
    QPainter painter(this);
    
    // Draw background for text
    painter.fillRect(m_textRect, QColor(0, 0, 0, 200));
    
    // Draw border around text
    painter.setPen(Qt::cyan);
    painter.drawRect(m_textRect);
    
    // Draw dimensions text
    QFont font("Arial", 10, QFont::Bold);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(m_textRect, Qt::AlignCenter, m_dimensionsText);
    
    // Also draw dimensions in the center for large selections
    QRect parentGeometry = parentWidget()->geometry();
    QRect selectionGeo = geometry();
    
    // If selection is large enough, also show centered dimensions
    if (selectionGeo.width() > 200 && selectionGeo.height() > 50) {
        QRect centerTextRect(
            selectionGeo.x() + selectionGeo.width()/2 - 60,
            selectionGeo.y() + selectionGeo.height()/2 - 15,
            120,
            30
        );
        
        painter.fillRect(centerTextRect, QColor(0, 0, 0, 180));
        painter.setPen(Qt::cyan);
        painter.drawRect(centerTextRect);
        painter.setPen(Qt::white);
        painter.drawText(centerTextRect, Qt::AlignCenter, m_dimensionsText);
    }
}