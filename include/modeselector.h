#ifndef MODESELECTOR_H
#define MODESELECTOR_H

#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

class ModeSelector : public QDialog
{
    Q_OBJECT

public:
    enum CaptureMode {
        FreeDrawMode,
        PrecisionMode
    };
    
    explicit ModeSelector(QWidget *parent = nullptr);
    ~ModeSelector();
    
    CaptureMode getSelectedMode() const { return m_selectedMode; }

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;  
private slots:
    void selectFreeDraw();
    void selectPrecision();

private:
    void setupUI();
    void fadeIn();
    void fadeOut();
    
    QPushButton *m_freeDrawBtn;
    QPushButton *m_precisionBtn;
    QLabel *m_titleLabel;
    QLabel *m_descriptionLabel;
    CaptureMode m_selectedMode;
    QPropertyAnimation *m_fadeAnimation;
};

#endif // MODESELECTOR_H