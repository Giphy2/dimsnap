#ifndef DIMENSIONINPUTDIALOG_H
#define DIMENSIONINPUTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QDoubleValidator>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QCheckBox>
#include "unitconverter.h"

class DimensionInputDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DimensionInputDialog(QWidget *parent = nullptr);
    ~DimensionInputDialog();

    // Get the entered values
    double getWidth() const;
    double getHeight() const;
    Unit getUnit() const;
    bool maintainAspectRatio() const;

    // Set initial values
    void setInitialDimensions(double width, double height, Unit unit);

signals:
    void dimensionsAccepted(double width, double height, Unit unit, bool keepAspectRatio);

private slots:
    void validateInput();
    void onUnitChanged(int index);
    void onWidthChanged(const QString &text);
    void onHeightChanged(const QString &text);
    void acceptDialog();

private:
    void setupUI();
    void convertDimensions(Unit newUnit);
    
    QLineEdit *m_widthInput;
    QLineEdit *m_heightInput;
    QComboBox *m_unitCombo;
    QCheckBox *m_aspectRatioCheck;
    QPushButton *m_okButton;
    QPushButton *m_cancelButton;
    
    UnitConverter *m_converter;
    Unit m_currentUnit;
    double m_currentWidth;
    double m_currentHeight;
    double m_aspectRatio;
};

#endif // DIMENSIONINPUTDIALOG_H