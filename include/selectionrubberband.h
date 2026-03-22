#ifndef SELECTIONRUBBERBAND_H
#define SELECTIONRUBBERBAND_H

#include <QRubberBand>
#include <QPainter>
#include <QRect>
#include <QFont>
#include <QFontMetrics>

class SelectionRubberBand : public QRubberBand
{
    Q_OBJECT

public:
    explicit SelectionRubberBand(Shape shape, QWidget *parent = nullptr);
    ~SelectionRubberBand();

    void setGeometry(const QRect &rect);
    void setDimensions(int width, int height);
    void setUnit(const QString &unit);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void updateDimensionsText();
    
    int m_width;
    int m_height;
    QString m_unit;
    QString m_dimensionsText;
    QRect m_textRect;
};

#endif // SELECTIONRUBBERBAND_H