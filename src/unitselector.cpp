#include "unitselector.h"
#include <QPainter>
#include <QGraphicsDropShadowEffect>

UnitSelector::UnitSelector(QWidget *parent)
    : QWidget(parent)
    , m_layout(nullptr)
    , m_buttonGroup(nullptr)
    , m_currentUnit(Unit::Pixels)
    , m_fadeAnimation(nullptr)
    , m_titleLabel(nullptr)
{
    setupUI();
}

UnitSelector::~UnitSelector()
{
}

void UnitSelector::setupUI()
{
    // Set window flags for a frameless popup that stays on top
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    
    // Set fixed size
    setFixedSize(320, 60);
    
    // Create main layout
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(10, 5, 10, 5);
    m_layout->setSpacing(5);
    
    // Add title
    m_titleLabel = new QLabel("Units:", this);
    m_titleLabel->setStyleSheet("QLabel { color: white; font-weight: bold; }");
    m_layout->addWidget(m_titleLabel);
    
    // Create button group
    m_buttonGroup = new QButtonGroup(this);
    m_buttonGroup->setExclusive(true);
    
    // Create unit buttons
    createUnitButton(Unit::Pixels, "■", "Pixels (px)");
    createUnitButton(Unit::Millimeters, "mm", "Millimeters (mm)");
    createUnitButton(Unit::Inches, "in", "Inches (in)");
    createUnitButton(Unit::Centimeters, "cm", "Centimeters (cm)");
    
    // Add stretch to push buttons to the left
    m_layout->addStretch();
    
    // Set default button
    if (m_buttons.contains(Unit::Pixels)) {
        m_buttons[Unit::Pixels]->setChecked(true);
    }
    
    // Setup fade animation
    m_fadeAnimation = new QPropertyAnimation(this, "windowOpacity", this);
    m_fadeAnimation->setDuration(200);
    
    // Add drop shadow effect
    QGraphicsDropShadowEffect *shadowEffect = new QGraphicsDropShadowEffect(this);
    shadowEffect->setBlurRadius(10);
    shadowEffect->setOffset(2);
    shadowEffect->setColor(QColor(0, 0, 0, 100));
    setGraphicsEffect(shadowEffect);
}

void UnitSelector::createUnitButton(Unit unit, const QString &icon, const QString &tooltip)
{
    QPushButton *button = new QPushButton(icon, this);
    button->setCheckable(true);
    button->setToolTip(tooltip);
    button->setFixedSize(40, 40);
    
    // Style the button
    button->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(40, 40, 40, 200);"
        "   color: white;"
        "   border: 1px solid #555;"
        "   border-radius: 5px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(60, 60, 60, 220);"
        "   border-color: #00a8ff;"
        "}"
        "QPushButton:checked {"
        "   background-color: #00a8ff;"
        "   border-color: white;"
        "}"
    );
    
    m_layout->insertWidget(m_layout->count() - 1, button); // Insert before stretch
    m_buttonGroup->addButton(button);
    m_buttons[unit] = button;
    
    connect(button, &QPushButton::clicked, [this, unit]() {
        setCurrentUnit(unit);
        emit unitChanged(unit);
    });
}

void UnitSelector::setCurrentUnit(Unit unit)
{
    if (m_buttons.contains(unit)) {
        m_buttons[unit]->setChecked(true);
        m_currentUnit = unit;
    }
}

void UnitSelector::show()
{
    // Position at top center of the screen
    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        QRect screenGeometry = screen->geometry();
        move(screenGeometry.center().x() - width() / 2, 20);
    }
    
    QWidget::show();
    fadeIn();
}

void UnitSelector::fadeIn()
{
    m_fadeAnimation->setStartValue(0.0);
    m_fadeAnimation->setEndValue(1.0);
    m_fadeAnimation->start();
}

void UnitSelector::fadeOut()
{
    m_fadeAnimation->setStartValue(1.0);
    m_fadeAnimation->setEndValue(0.0);
    m_fadeAnimation->start();
}

void UnitSelector::hide()
{
    fadeOut();
    // Actual hide will happen after animation
    connect(m_fadeAnimation, &QPropertyAnimation::finished, this, &QWidget::hide, Qt::UniqueConnection);
}

void UnitSelector::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw semi-transparent background
    painter.setBrush(QColor(30, 30, 30, 230));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    // Draw border
    painter.setPen(QPen(QColor(100, 100, 100, 150), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 8, 8);
}

void UnitSelector::onUnitButtonClicked()
{
    // Intentionally left blank.
    // Unit selection is handled via per-button lambdas in createUnitButton().
}