#ifndef NOTIFICATIONTOAST_H
#define NOTIFICATIONTOAST_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QVBoxLayout>

class NotificationToast : public QWidget
{
    Q_OBJECT

public:
    enum NotificationType {
        Info,
        Success,
        Warning,
        Error
    };
    
    static void show(const QString &message, NotificationType type = Info, int duration = 3000);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    explicit NotificationToast(const QString &message, NotificationType type, int duration, QWidget *parent = nullptr);
    ~NotificationToast();
    
    void setupUI();
    void fadeIn();
    void fadeOut();
    
    QLabel *m_messageLabel;
    QTimer *m_timer;
    QPropertyAnimation *m_fadeAnimation;
    NotificationType m_type;
};

#endif // NOTIFICATIONTOAST_H
