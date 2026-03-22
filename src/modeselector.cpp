#include "modeselector.h"
#include <QApplication>
#include <QScreen>
#include <QKeyEvent>
#include <QStyleOption>
#include <QPainter>
#include <QPen>
#include <QShowEvent>
#include <QHBoxLayout>

ModeSelector::ModeSelector(QWidget *parent)
    : QDialog(parent)
    , m_selectedMode(FreeDrawMode)
{
    setupUI();
}

ModeSelector::~ModeSelector()
{
}

void ModeSelector::setupUI()
{
    // Make it frameless and transparent
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Dialog);
    setAttribute(Qt::WA_TranslucentBackground);
    setModal(true);
    
    // Set size
    setFixedSize(500, 350);
    
    // Center on screen
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeo = screen ? screen->geometry() : QRect(0, 0, 1920, 1080);
    move(screenGeo.center() - rect().center());
    
    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(20);
    
    // Title
    m_titleLabel = new QLabel("DimSnap - Choose Capture Mode", this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    m_titleLabel->setStyleSheet("QLabel { color: white; }");
    mainLayout->addWidget(m_titleLabel);
    
    // Description
    m_descriptionLabel = new QLabel(
        "Select how you want to capture your screenshot:", this);
    m_descriptionLabel->setAlignment(Qt::AlignCenter);
    QFont descFont = m_descriptionLabel->font();
    descFont.setPointSize(11);
    m_descriptionLabel->setFont(descFont);
    m_descriptionLabel->setStyleSheet("QLabel { color: #cccccc; }");
    mainLayout->addWidget(m_descriptionLabel);
    
    mainLayout->addSpacing(20);
    
    // Buttons layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    
    // Free Draw Button
    m_freeDrawBtn = new QPushButton(this);
    m_freeDrawBtn->setFixedSize(180, 140);
    m_freeDrawBtn->setCursor(Qt::PointingHandCursor);
    
    QVBoxLayout *freeLayout = new QVBoxLayout(m_freeDrawBtn);
    freeLayout->setAlignment(Qt::AlignCenter);
    
    QLabel *freeIcon = new QLabel("✎", m_freeDrawBtn);
    freeIcon->setAlignment(Qt::AlignCenter);
    QFont iconFont = freeIcon->font();
    iconFont.setPointSize(48);
    freeIcon->setFont(iconFont);
    freeIcon->setStyleSheet("QLabel { color: #00a8ff; }");
    
    QLabel *freeTitle = new QLabel("Free Draw", m_freeDrawBtn);
    freeTitle->setAlignment(Qt::AlignCenter);
    QFont freeFont = freeTitle->font();
    freeFont.setPointSize(14);
    freeFont.setBold(true);
    freeTitle->setFont(freeFont);
    
    QLabel *freeDesc = new QLabel("Click and drag to select\nany rectangular area", m_freeDrawBtn);
    freeDesc->setAlignment(Qt::AlignCenter);
    freeDesc->setWordWrap(true);
    freeDesc->setStyleSheet("QLabel { color: #aaaaaa; font-size: 10px; }");
    
    freeLayout->addWidget(freeIcon);
    freeLayout->addWidget(freeTitle);
    freeLayout->addWidget(freeDesc);
    
    // Precision Button
    m_precisionBtn = new QPushButton(this);
    m_precisionBtn->setFixedSize(180, 140);
    m_precisionBtn->setCursor(Qt::PointingHandCursor);
    
    QVBoxLayout *precisionLayout = new QVBoxLayout(m_precisionBtn);
    precisionLayout->setAlignment(Qt::AlignCenter);
    
    QLabel *precisionIcon = new QLabel("📐", m_precisionBtn);
    precisionIcon->setAlignment(Qt::AlignCenter);
    precisionIcon->setFont(iconFont);
    precisionIcon->setStyleSheet("QLabel { color: #00a8ff; }");
    
    QLabel *precisionTitle = new QLabel("Precision Mode", m_precisionBtn);
    precisionTitle->setAlignment(Qt::AlignCenter);
    precisionTitle->setFont(freeFont);
    
    QLabel *precisionDesc = new QLabel("Enter exact dimensions first,\nthen drag to position", m_precisionBtn);
    precisionDesc->setAlignment(Qt::AlignCenter);
    precisionDesc->setWordWrap(true);
    precisionDesc->setStyleSheet("QLabel { color: #aaaaaa; font-size: 10px; }");
    
    precisionLayout->addWidget(precisionIcon);
    precisionLayout->addWidget(precisionTitle);
    precisionLayout->addWidget(precisionDesc);
    
    buttonLayout->addWidget(m_freeDrawBtn);
    buttonLayout->addWidget(m_precisionBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    // Cancel button
    QPushButton *cancelBtn = new QPushButton("Cancel (Esc)", this);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setFixedSize(120, 35);
    cancelBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(80, 80, 80, 200);"
        "   color: white;"
        "   border: 1px solid #666;"
        "   border-radius: 5px;"
        "   font-size: 12px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(100, 100, 100, 220);"
        "}"
    );
    
    QHBoxLayout *cancelLayout = new QHBoxLayout();
    cancelLayout->addStretch();
    cancelLayout->addWidget(cancelBtn);
    cancelLayout->addStretch();
    mainLayout->addLayout(cancelLayout);
    
    // Style the buttons
    QString buttonStyle = 
        "QPushButton {"
        "   background-color: rgba(40, 40, 40, 200);"
        "   border: 2px solid #555;"
        "   border-radius: 10px;"
        "   color: white;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(60, 60, 60, 220);"
        "   border-color: #00a8ff;"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(30, 30, 30, 220);"
        "}";
    
    m_freeDrawBtn->setStyleSheet(buttonStyle);
    m_precisionBtn->setStyleSheet(buttonStyle);
    
    // Connect signals
    connect(m_freeDrawBtn, &QPushButton::clicked, this, &ModeSelector::selectFreeDraw);
    connect(m_precisionBtn, &QPushButton::clicked, this, &ModeSelector::selectPrecision);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    
    // Fade animation
    m_fadeAnimation = new QPropertyAnimation(this);
    m_fadeAnimation->setTargetObject(this);
    m_fadeAnimation->setPropertyName("windowOpacity");
    m_fadeAnimation->setDuration(200);
    
    // Set background opacity
    setWindowOpacity(0);
}

void ModeSelector::selectFreeDraw()
{
    m_selectedMode = FreeDrawMode;
    accept();
}

void ModeSelector::selectPrecision()
{
    m_selectedMode = PrecisionMode;
    accept();
}

void ModeSelector::mousePressEvent(QMouseEvent *event)
{
    // Allow clicking outside to cancel
    if (!rect().contains(event->pos())) {
        reject();
    }
}

void ModeSelector::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw semi-transparent background
    painter.setBrush(QColor(20, 20, 20, 230));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 15, 15);
    
    // Draw border
    painter.setPen(QPen(QColor(0, 168, 255, 100), 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 15, 15);
}

void ModeSelector::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        reject();
        event->accept();   // ✅ add this
    }
}

void ModeSelector::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    
    // Fade in
    m_fadeAnimation->setStartValue(0.0);
    m_fadeAnimation->setEndValue(1.0);
    m_fadeAnimation->start();
}