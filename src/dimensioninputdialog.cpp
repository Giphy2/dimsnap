#include "dimensioninputdialog.h"
#include <QMessageBox>
#include <QFormLayout>

DimensionInputDialog::DimensionInputDialog(QWidget *parent)
    : QDialog(parent)
    , m_converter(new UnitConverter(this))
    , m_currentUnit(Unit::Pixels)
    , m_currentWidth(800)
    , m_currentHeight(600)
    , m_aspectRatio(800.0/600.0)
{
    setupUI();
}

DimensionInputDialog::~DimensionInputDialog()
{
}

void DimensionInputDialog::setupUI()
{
    setWindowTitle("Enter Dimensions");
    setModal(true);
    setMinimumWidth(350);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Input group
    QGroupBox *inputGroup = new QGroupBox("Selection Size");
    QFormLayout *formLayout = new QFormLayout(inputGroup);
    
    // Width input
    m_widthInput = new QLineEdit();
    m_widthInput->setPlaceholderText("Enter width");
    m_widthInput->setValidator(new QDoubleValidator(0.1, 10000, 2, this));
    formLayout->addRow("Width:", m_widthInput);
    
    // Height input
    m_heightInput = new QLineEdit();
    m_heightInput->setPlaceholderText("Enter height");
    m_heightInput->setValidator(new QDoubleValidator(0.1, 10000, 2, this));
    formLayout->addRow("Height:", m_heightInput);
    
    // Unit selection
    m_unitCombo = new QComboBox();
    for (Unit unit : m_converter->getAvailableUnits()) {
        m_unitCombo->addItem(m_converter->unitToString(unit));
    }
    formLayout->addRow("Unit:", m_unitCombo);
    
    // Aspect ratio lock
    m_aspectRatioCheck = new QCheckBox("Maintain aspect ratio");
    m_aspectRatioCheck->setChecked(false);
    formLayout->addRow("", m_aspectRatioCheck);
    
    mainLayout->addWidget(inputGroup);
    
    // Preview text
    QLabel *previewLabel = new QLabel(
        "After setting dimensions, you can drag the fixed-size box\n"
        "to the exact position you want to capture."
    );
    previewLabel->setStyleSheet("QLabel { color: gray; font-style: italic; }");
    previewLabel->setWordWrap(true);
    mainLayout->addWidget(previewLabel);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_okButton = new QPushButton("Set Dimensions");
    m_cancelButton = new QPushButton("Cancel");
    
    m_okButton->setDefault(true);
    m_okButton->setEnabled(false); // Disabled until valid input
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Set initial values
    setInitialDimensions(800, 600, Unit::Pixels);
    
    // Connect signals
    connect(m_widthInput, &QLineEdit::textChanged, this, &DimensionInputDialog::onWidthChanged);
    connect(m_heightInput, &QLineEdit::textChanged, this, &DimensionInputDialog::onHeightChanged);
    connect(m_unitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &DimensionInputDialog::onUnitChanged);
    connect(m_aspectRatioCheck, &QCheckBox::toggled, this, &DimensionInputDialog::validateInput);
    connect(m_okButton, &QPushButton::clicked, this, &DimensionInputDialog::acceptDialog);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void DimensionInputDialog::setInitialDimensions(double width, double height, Unit unit)
{
    m_currentWidth = width;
    m_currentHeight = height;
    m_currentUnit = unit;
    m_aspectRatio = width / height;
    
    // Update UI
    m_widthInput->setText(QString::number(width));
    m_heightInput->setText(QString::number(height));
    m_unitCombo->setCurrentText(m_converter->unitToString(unit));
    
    validateInput();
}

void DimensionInputDialog::onUnitChanged(int index)
{
    Unit newUnit = static_cast<Unit>(index);
    if (newUnit != m_currentUnit) {
        convertDimensions(newUnit);
        m_currentUnit = newUnit;
    }
}

void DimensionInputDialog::convertDimensions(Unit newUnit)
{
    // Convert current dimensions to new unit
    QScreen *screen = QGuiApplication::primaryScreen();
    
    double newWidth, newHeight;
    
    // Convert from current unit to pixels first, then to new unit
    if (m_currentUnit == Unit::Pixels) {
        newWidth = m_currentWidth;
        newHeight = m_currentHeight;
    } else {
        // Convert from physical to pixels
        newWidth = m_converter->convertFromMillimeters(m_currentWidth, screen);
        newHeight = m_converter->convertFromMillimeters(m_currentHeight, screen);
    }
    
    // Now convert pixels to target unit
    switch (newUnit) {
        case Unit::Pixels:
            // Already in pixels
            break;
        case Unit::Millimeters:
            newWidth = m_converter->convertToMillimeters(newWidth, screen);
            newHeight = m_converter->convertToMillimeters(newHeight, screen);
            break;
        case Unit::Inches:
            newWidth = m_converter->convertToInches(newWidth, screen);
            newHeight = m_converter->convertToInches(newHeight, screen);
            break;
        case Unit::Centimeters:
            newWidth = m_converter->convertToCentimeters(newWidth, screen);
            newHeight = m_converter->convertToCentimeters(newHeight, screen);
            break;
    }
    
    // Update display
    m_widthInput->setText(QString::number(newWidth, 'f', 2));
    m_heightInput->setText(QString::number(newHeight, 'f', 2));
}

void DimensionInputDialog::onWidthChanged(const QString &text)
{
    bool ok;
    double width = text.toDouble(&ok);
    
    if (ok && width > 0 && m_aspectRatioCheck->isChecked()) {
        // Maintain aspect ratio
        double height = width / m_aspectRatio;
        m_heightInput->setText(QString::number(height, 'f', 2));
    }
    
    validateInput();
}

void DimensionInputDialog::onHeightChanged(const QString &text)
{
    bool ok;
    double height = text.toDouble(&ok);
    
    if (ok && height > 0 && m_aspectRatioCheck->isChecked()) {
        // Maintain aspect ratio
        double width = height * m_aspectRatio;
        m_widthInput->setText(QString::number(width, 'f', 2));
    }
    
    validateInput();
}

void DimensionInputDialog::validateInput()
{
    bool widthOk, heightOk;
    double width = m_widthInput->text().toDouble(&widthOk);
    double height = m_heightInput->text().toDouble(&heightOk);
    
    bool valid = widthOk && heightOk && width > 0 && height > 0;
    m_okButton->setEnabled(valid);
    
    if (valid) {
        m_currentWidth = width;
        m_currentHeight = height;
        m_aspectRatio = width / height;
    }
}

void DimensionInputDialog::acceptDialog()
{
    if (!m_okButton->isEnabled()) {
        return;
    }
    
    double width = m_widthInput->text().toDouble();
    double height = m_heightInput->text().toDouble();
    Unit unit = static_cast<Unit>(m_unitCombo->currentIndex());
    bool keepAspectRatio = m_aspectRatioCheck->isChecked();
    
    emit dimensionsAccepted(width, height, unit, keepAspectRatio);
    accept();
    // Ensure the dialog disappears immediately after confirming dimensions.
    close();
}

double DimensionInputDialog::getWidth() const
{
    return m_currentWidth;
}

double DimensionInputDialog::getHeight() const
{
    return m_currentHeight;
}

Unit DimensionInputDialog::getUnit() const
{
    return m_currentUnit;
}

bool DimensionInputDialog::maintainAspectRatio() const
{
    return m_aspectRatioCheck->isChecked();
}