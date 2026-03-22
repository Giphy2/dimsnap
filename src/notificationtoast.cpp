#include "notificationtoast.h"
#include <QApplication>
#include <QScreen>
#include <QPainter>

QList<NotificationToast*> g_activeToasts;

NotificationToast::NotificationToast(const QString &message, NotificationType type, int duration, QWidget *parent)
    : QWidget(parent)
    , m_type(type)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);
    
    setupUI();
    m_messageLabel->setText(message);
    
    // Position at bottom-right of screen
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeo = screen->geometry();
    
    // Stack notifications
    int offset = 10;
    for (NotificationToast *toast : g_activeToasts) {
        if (toast && !toast->isHidden()) {
            offset += toast->height() + 5;
        }
    }
    
    move(screenGeo.right() - width() - 20, 
         screenGeo.bottom() - height() - 20 - offset);
    
    g_activeToasts.append(this);
    
    // Auto-close timer
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, &NotificationToast::fadeOut);
    m_timer->start(duration);
    
    // Fade in
    fadeIn();
    
    // Remove from list when closed
    connect(this, &QObject::destroyed, [this]() {
        g_activeToasts.removeAll(this);
    });
}

NotificationToast::~NotificationToast()
{
}

void NotificationToast::setupUI()
{
    setFixedSize(350, 70);
    
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(15, 10, 15, 10);
    
    m_messageLabel = new QLabel();
    m_messageLabel->setWordWrap(true);
    m_messageLabel->setAlignment(Qt::AlignCenter);
    QFont font = m_messageLabel->font();
    font.setPointSize(10);
    m_messageLabel->setFont(font);
    
    layout->addWidget(m_messageLabel);
    
    // Set styles based on type
    QString color;
    switch (m_type) {
        case Success:
            color = "#4caf50";
            break;
        case Warning:
            color = "#ff9800";
            break;
        case Error:
            color = "#f44336";
            break;
        default:
            color = "#00a8ff";
            break;
    }
    
    setStyleSheet(QString(
        "NotificationToast {"
        "   background-color: rgba(30, 30, 30, 230);"
        "   border-left: 4px solid %1;"
        "   border-radius: 5px;"
        "}"
        "QLabel {"
        "   color: white;"
        "}"
    ).arg(color));
}

void NotificationToast::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw shadow
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 80));
    painter.drawRoundedRect(rect().adjusted(2, 2, -2, -2), 5, 5);
    
    // Draw main background
    painter.setBrush(QColor(30, 30, 30, 240));
    painter.drawRoundedRect(rect(), 5, 5);
}

void NotificationToast::fadeIn()
{
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(effect);
    
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(200);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void NotificationToast::fadeOut()
{
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(effect);
    
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(200);
    animation->setStartValue(1.0);
    animation->setEndValue(0.0);
    connect(animation, &QPropertyAnimation::finished, this, &QWidget::close);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void NotificationToast::show(const QString &message, NotificationType type, int duration)
{
    NotificationToast *toast = new NotificationToast(message, type, duration);
    toast->QWidget::show();
}
