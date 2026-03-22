#ifndef UNITSELECTOR_H
#define UNITSELECTOR_H

#include <QWidget>
#include <QPushButton>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include "unitconverter.h"

class UnitSelector : public QWidget
{
    Q_OBJECT

public:
    explicit UnitSelector(QWidget *parent = nullptr);
    ~UnitSelector();

    void setCurrentUnit(Unit unit);
    Unit getCurrentUnit() const { return m_currentUnit; }
    
    void show();
    void hide();
    void fadeIn();
    void fadeOut();

signals:
    void unitChanged(Unit newUnit);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onUnitButtonClicked();

private:
    void setupUI();
    void createUnitButton(Unit unit, const QString &icon, const QString &tooltip);
    
    QHBoxLayout *m_layout;
    QButtonGroup *m_buttonGroup;
    QMap<Unit, QPushButton*> m_buttons;
    Unit m_currentUnit;
    
    QPropertyAnimation *m_fadeAnimation;
    QLabel *m_titleLabel;
};

#endif // UNITSELECTOR_H