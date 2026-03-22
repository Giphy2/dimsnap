#include "captureoverlay.h"

#include "selectionrubberband.h"
#include "screencapture.h"
#include "platformmanager.h"
#ifdef Q_OS_WIN
#include "windowsintegration.h"
#endif

#include <QDateTime>
#include <QDebug>
#include <QFont>
#include <QGuiApplication>
#include <QPainter>
#include <QPen>
#include <QScreen>
#include <QTimer>

CaptureOverlay::CaptureOverlay(QWidget *parent,
                               ModeSelector::CaptureMode mode,
                               double precisionWidth,
                               double precisionHeight,
                               Unit precisionUnit)
    : QWidget(parent)
    , m_selecting(false)
    , m_mode(mode)
    , m_rubberBand(nullptr)
    , m_originalScreen()
    , m_unitConverter(new UnitConverter(this))
    , m_unitSelector(new UnitSelector())
    , m_currentUnit(Settings::instance()->defaultUnit())
    , m_settings(Settings::instance())
    , m_fixedRubberBand(nullptr)
    , m_precisionWidth(precisionWidth)
    , m_precisionHeight(precisionHeight)
    , m_precisionUnit(precisionUnit)
{
    connect(m_unitSelector, &UnitSelector::unitChanged,
            this, &CaptureOverlay::onUnitChanged);

    setupOverlay();

    QTimer::singleShot(500, [this]() {
        if (m_unitSelector) {
            m_unitSelector->setCurrentUnit(m_currentUnit);
            m_unitSelector->show();
        }
    });

    if (m_mode == ModeSelector::FreeDrawMode) {
        setupFreeDrawMode();
    } else {
        setupPrecisionMode();
    }
}

CaptureOverlay::~CaptureOverlay()
{
    if (m_unitSelector) {
        m_unitSelector->close();
        delete m_unitSelector;
    }

    if (m_rubberBand) {
        delete m_rubberBand;
    }
}

void CaptureOverlay::setupOverlay()
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);

    QRect screenGeometry;
    for (QScreen *screen : QGuiApplication::screens()) {
        if (!screen) continue;
        screenGeometry = screenGeometry.united(screen->geometry());
    }
    if (screenGeometry.isNull()) {
        if (QScreen *primary = QGuiApplication::primaryScreen()) {
            screenGeometry = primary->geometry();
        }
    }
    setGeometry(screenGeometry);

    m_originalScreen = grabScreen();
    setFocusPolicy(Qt::StrongFocus);
    setFocus();
    showFullScreen();
}

void CaptureOverlay::setupFreeDrawMode()
{
    m_rubberBand = new SelectionRubberBand(QRubberBand::Rectangle, this);
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    showNotification("Free Draw Mode - Click and drag to select area");
}

void CaptureOverlay::setupPrecisionMode()
{
    if (m_precisionWidth <= 0.0 || m_precisionHeight <= 0.0) {
        showNotification("Invalid precision dimensions");
        close();
        return;
    }

    if (!m_fixedRubberBand) {
        m_fixedRubberBand = new FixedSizeRubberBand(this);
    }

    m_fixedRubberBand->setDimensions(m_precisionWidth, m_precisionHeight, m_precisionUnit);
    m_fixedRubberBand->show();
    m_currentUnit = m_precisionUnit;
    m_unitSelector->setCurrentUnit(m_currentUnit);
}

void CaptureOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.drawPixmap(0, 0, m_originalScreen);

    const int opacity = m_settings->overlayOpacity();
    painter.fillRect(rect(), QColor(0, 0, 0, opacity));

    if (m_mode == ModeSelector::FreeDrawMode && m_rubberBand && !m_rubberBand->isHidden()) {
        const QRect selectionRect = m_rubberBand->geometry();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);
        painter.setPen(QPen(Qt::cyan, 2, Qt::SolidLine));
        painter.drawRect(selectionRect);
    } else if (m_mode == ModeSelector::PrecisionMode && m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        const QRect selectionRect = m_fixedRubberBand->getSelectionRect();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);
        painter.setPen(QPen(Qt::cyan, 2, Qt::SolidLine));
        painter.drawRect(selectionRect);
    }

    drawInfoText(painter);
}

void CaptureOverlay::drawInfoText(QPainter &painter)
{
    QStringList instructions;

    if (m_mode == ModeSelector::PrecisionMode) {
        instructions << "PRECISION MODE";
        instructions << "Drag the box to position";
        instructions << "↑↓←→: Nudge • Shift+Arrow: Faster nudge";
        instructions << "Enter: Capture • Esc: Cancel";
    } else {
        if (m_selecting) {
            instructions << "Release mouse to select area";
        } else {
            instructions << "FREE DRAW MODE";
            instructions << "Click and drag to select area";
        }
        instructions << "Enter: Capture • Esc: Cancel";
    }

    QFont font("Arial", 10);
    painter.setFont(font);

    int y = 10;
    for (const QString &line : instructions) {
        const QRect textRect(10, y, 600, 25);
        painter.fillRect(textRect, QColor(0, 0, 0, 200));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, line);
        y += 28;
    }
}

QPixmap CaptureOverlay::grabScreen()
{
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    if (!primaryScreen) return QPixmap();
    return primaryScreen->grabWindow(0);
}

void CaptureOverlay::mousePressEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_rubberBand) {
        event->ignore();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        m_startPoint = event->pos();
        m_rubberBand->setGeometry(QRect(m_startPoint, QSize()));
        m_rubberBand->show();
        m_selecting = true;
    }
}

void CaptureOverlay::mouseMoveEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting || !m_rubberBand) {
        event->ignore();
        return;
    }

    m_endPoint = event->pos();
    const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
    m_rubberBand->setGeometry(selectionRect);
    m_rubberBand->setDimensions(selectionRect.width(), selectionRect.height());
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    update();
}

void CaptureOverlay::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting) {
        event->ignore();
        return;
    }

    if (event->button() != Qt::LeftButton) return;

    m_selecting = false;
    m_endPoint = event->pos();

    const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
    if (selectionRect.width() > 5 && selectionRect.height() > 5) {
        captureSelection();
    } else {
        m_rubberBand->hide();
        update();
    }
}

void CaptureOverlay::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        cancelCapture();
        return;
    }

    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        captureSelection();
        return;
    }
}

void CaptureOverlay::captureSelection()
{
    QRect selectionRect;

    if (m_mode == ModeSelector::PrecisionMode &&
        m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        selectionRect = m_fixedRubberBand->getSelectionRect();
    } else if (m_mode == ModeSelector::FreeDrawMode &&
               m_rubberBand && !m_rubberBand->isHidden()) {
        selectionRect = m_rubberBand->geometry();
    } else {
        showNotification("No area selected");
        return;
    }

    const QPixmap capture = m_originalScreen.copy(selectionRect);
    if (!capture.isNull()) {
        if (m_settings->autoCopyToClipboard()) {
            ScreenCapture::copyToClipboard(capture);
        }

        if (m_settings->autoSave()) {
            const QString savePath = m_settings->saveLocation();
            const QString timestamp = QDateTime::currentDateTime().toString(m_settings->filenamePattern());
            const QString filename = QString("%1/%2.png").arg(savePath, timestamp);
            ScreenCapture::saveToFile(capture, filename);
        }
    }

    close();
}

void CaptureOverlay::cancelCapture()
{
    close();
}

void CaptureOverlay::onUnitChanged(Unit newUnit)
{
    m_currentUnit = newUnit;
    m_settings->setDefaultUnit(newUnit);
    m_settings->sync();

    if (m_rubberBand && !m_rubberBand->isHidden()) {
        m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    }

    if (m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        m_fixedRubberBand->setUnit(m_currentUnit);
    }
}

void CaptureOverlay::showNotification(const QString &message)
{
    qDebug() << message;
}

#if 0

#include "captureoverlay.h"

#include "selectionrubberband.h"
#include "screencapture.h"

#include <QDateTime>
#include <QDebug>
#include <QFont>
#include <QGuiApplication>
#include <QPainter>
#include <QPen>
#include <QScreen>
#include <QTimer>

CaptureOverlay::CaptureOverlay(QWidget *parent,
                               ModeSelector::CaptureMode mode,
                               double precisionWidth,
                               double precisionHeight,
                               Unit precisionUnit)
    : QWidget(parent)
    , m_selecting(false)
    , m_mode(mode)
    , m_rubberBand(nullptr)
    , m_originalScreen()
    , m_unitConverter(new UnitConverter(this))
    , m_unitSelector(new UnitSelector())
    , m_currentUnit(Settings::instance()->defaultUnit())
    , m_settings(Settings::instance())
    , m_fixedRubberBand(nullptr)
    , m_precisionWidth(precisionWidth)
    , m_precisionHeight(precisionHeight)
    , m_precisionUnit(precisionUnit)
{
    connect(m_unitSelector, &UnitSelector::unitChanged,
            this, &CaptureOverlay::onUnitChanged);

    setupOverlay();

    QTimer::singleShot(500, [this]() {
        if (m_unitSelector) {
            m_unitSelector->setCurrentUnit(m_currentUnit);
            m_unitSelector->show();
        }
    });

    if (m_mode == ModeSelector::FreeDrawMode) {
        setupFreeDrawMode();
    } else {
        setupPrecisionMode();
    }
}

CaptureOverlay::~CaptureOverlay()
{
    if (m_unitSelector) {
        m_unitSelector->close();
        delete m_unitSelector;
    }

    if (m_rubberBand) {
        delete m_rubberBand;
    }
}

void CaptureOverlay::setupOverlay()
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);

    QRect screenGeometry;
    for (QScreen *screen : QGuiApplication::screens()) {
        if (!screen) continue;
        screenGeometry = screenGeometry.united(screen->geometry());
    }
    if (screenGeometry.isNull()) {
        if (QScreen *primary = QGuiApplication::primaryScreen()) {
            screenGeometry = primary->geometry();
        }
    }
    setGeometry(screenGeometry);

    m_originalScreen = grabScreen();

    setFocusPolicy(Qt::StrongFocus);
    setFocus();
    showFullScreen();
}

void CaptureOverlay::setupFreeDrawMode()
{
    m_rubberBand = new SelectionRubberBand(QRubberBand::Rectangle, this);
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    showNotification("Free Draw Mode - Click and drag to select area");
}

void CaptureOverlay::setupPrecisionMode()
{
    if (m_precisionWidth <= 0.0 || m_precisionHeight <= 0.0) {
        showNotification("Invalid precision dimensions");
        close();
        return;
    }

    if (!m_fixedRubberBand) {
        m_fixedRubberBand = new FixedSizeRubberBand(this);
    }

    m_fixedRubberBand->setDimensions(m_precisionWidth, m_precisionHeight, m_precisionUnit);
    m_fixedRubberBand->show();
    m_currentUnit = m_precisionUnit;
    m_unitSelector->setCurrentUnit(m_currentUnit);

    showNotification(QString("Precision Mode: %1 x %2 %3")
                     .arg(m_precisionWidth)
                     .arg(m_precisionHeight)
                     .arg(m_unitConverter->unitToString(m_precisionUnit)));
}

void CaptureOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.drawPixmap(0, 0, m_originalScreen);

    const int opacity = m_settings->overlayOpacity();
    painter.fillRect(rect(), QColor(0, 0, 0, opacity));

    if (m_mode == ModeSelector::FreeDrawMode && m_rubberBand && !m_rubberBand->isHidden()) {
        const QRect selectionRect = m_rubberBand->geometry();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);
        painter.setPen(QPen(Qt::cyan, 2, Qt::SolidLine));
        painter.drawRect(selectionRect);
    } else if (m_mode == ModeSelector::PrecisionMode && m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        const QRect selectionRect = m_fixedRubberBand->getSelectionRect();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);
        painter.setPen(QPen(Qt::cyan, 2, Qt::SolidLine));
        painter.drawRect(selectionRect);
    }

    drawInfoText(painter);
}

void CaptureOverlay::drawInfoText(QPainter &painter)
{
    QStringList instructions;

    if (m_mode == ModeSelector::PrecisionMode) {
        instructions << "PRECISION MODE";
        instructions << "Drag the box to position";
        instructions << "↑↓←→: Nudge • Shift+Arrow: Faster nudge";
        instructions << "Enter: Capture • Esc: Cancel";
    } else {
        if (m_selecting) {
            instructions << "Release mouse to select area";
        } else {
            instructions << "FREE DRAW MODE";
            instructions << "Click and drag to select area";
        }
        instructions << "Enter: Capture • Esc: Cancel";
    }

    QFont font("Arial", 10);
    painter.setFont(font);

    int y = 10;
    for (const QString &line : instructions) {
        const QRect textRect(10, y, 600, 25);
        painter.fillRect(textRect, QColor(0, 0, 0, 200));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, line);
        y += 28;
    }
}

QPixmap CaptureOverlay::grabScreen()
{
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    if (!primaryScreen) return QPixmap();
    return primaryScreen->grabWindow(0);
}

void CaptureOverlay::mousePressEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_rubberBand) {
        event->ignore();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        m_startPoint = event->pos();
        m_rubberBand->setGeometry(QRect(m_startPoint, QSize()));
        m_rubberBand->show();
        m_selecting = true;
    }
}

void CaptureOverlay::mouseMoveEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting || !m_rubberBand) {
        event->ignore();
        return;
    }

    m_endPoint = event->pos();
    const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
    m_rubberBand->setGeometry(selectionRect);
    m_rubberBand->setDimensions(selectionRect.width(), selectionRect.height());
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    update();
}

void CaptureOverlay::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting) {
        event->ignore();
        return;
    }

    if (event->button() != Qt::LeftButton) return;

    m_selecting = false;
    m_endPoint = event->pos();

    const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
    if (selectionRect.width() > 5 && selectionRect.height() > 5) {
        captureSelection();
    } else {
        m_rubberBand->hide();
        update();
    }
}

void CaptureOverlay::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        cancelCapture();
        return;
    }

    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        captureSelection();
        return;
    }
}

void CaptureOverlay::captureSelection()
{
    QRect selectionRect;

    if (m_mode == ModeSelector::PrecisionMode &&
        m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        selectionRect = m_fixedRubberBand->getSelectionRect();
    } else if (m_mode == ModeSelector::FreeDrawMode &&
               m_rubberBand && !m_rubberBand->isHidden()) {
        selectionRect = m_rubberBand->geometry();
    } else {
        showNotification("No area selected");
        return;
    }

    const QPixmap capture = ScreenCapture::captureRegion(selectionRect);
    if (!capture.isNull()) {
        if (m_settings->autoCopyToClipboard()) {
            ScreenCapture::copyToClipboard(capture);
        }

        if (m_settings->autoSave()) {
            const QString savePath = m_settings->saveLocation();
            const QString timestamp = QDateTime::currentDateTime().toString(m_settings->filenamePattern());
            const QString filename = QString("%1/%2.png").arg(savePath, timestamp);
            ScreenCapture::saveToFile(capture, filename);
        }
    }

    close();
}

void CaptureOverlay::cancelCapture()
{
    close();
}

void CaptureOverlay::onUnitChanged(Unit newUnit)
{
    m_currentUnit = newUnit;
    m_settings->setDefaultUnit(newUnit);
    m_settings->sync();

    if (m_rubberBand && !m_rubberBand->isHidden()) {
        m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    }

    if (m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        m_fixedRubberBand->setUnit(m_currentUnit);
    }
}

void CaptureOverlay::showNotification(const QString &message)
{
    qDebug() << message;
}

#include "captureoverlay.h"

#include "selectionrubberband.h"
#include "screencapture.h"
#include "fixedsizerubberband.h"
#include "platformmanager.h"
#ifdef Q_OS_WIN
#include "windowsintegration.h"
#endif

#include <QDateTime>
#include <QDebug>
#include <QGuiApplication>
#include <QPainter>
#include <QPen>
#include <QFont>
#include <QScreen>
#include <QTimer>

CaptureOverlay::CaptureOverlay(QWidget *parent, ModeSelector::CaptureMode mode)
    : QWidget(parent)
    , m_selecting(false)
    , m_mode(mode)
    , m_waitingForDimensions(false)
    , m_rubberBand(nullptr)
    , m_originalScreen()
    , m_unitConverter(new UnitConverter(this))
    , m_unitSelector(new UnitSelector())
    , m_currentUnit(Settings::instance()->defaultUnit())
    , m_settings(Settings::instance())
    , m_fixedRubberBand(nullptr)
    , m_dimensionDialog(new DimensionInputDialog(this))
{
    connect(m_unitSelector, &UnitSelector::unitChanged,
            this, &CaptureOverlay::onUnitChanged);
    connect(m_dimensionDialog, &DimensionInputDialog::dimensionsAccepted,
            this, &CaptureOverlay::onDimensionsAccepted);

    setupOverlay();

    // Show unit selector even before precision dimensions are entered.
    QTimer::singleShot(500, [this]() {
        if (m_unitSelector) {
            m_unitSelector->setCurrentUnit(m_currentUnit);
            m_unitSelector->show();
        }
    });

    if (m_mode == ModeSelector::FreeDrawMode) {
        setupFreeDrawMode();
    } else {
        setupPrecisionMode();
    }
}

CaptureOverlay::~CaptureOverlay()
{
    if (m_unitSelector) {
        m_unitSelector->close();
        delete m_unitSelector;
    }

    if (m_rubberBand) {
        delete m_rubberBand;
    }
    // m_fixedRubberBand and m_dimensionDialog have this widget as parent.
}

void CaptureOverlay::setupOverlay()
{
    // Make window fullscreen and transparent
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);
    
    // Platform-specific optimizations
    PlatformManager *pm = PlatformManager::instance();
    
    if (pm->currentPlatform() == PlatformManager::macOS) {
        // macOS specific: use native fullscreen
        setWindowFlags(windowFlags() | Qt::WindowFullscreenButtonHint);
        
        // Handle retina displays
        qreal scaleFactor = pm->devicePixelRatio();
        if (scaleFactor > 1.0) {
            // Enable high DPI scaling
            setAttribute(Qt::WA_AcceptTouchEvents);
        }
    }
    else if (pm->currentPlatform() == PlatformManager::Linux) {
        if (pm->isWayland()) {
            // Wayland specific: use different screenshot method
            qDebug() << "Running on Wayland - using pipewire for capture";
        }
    }
    else if (pm->currentPlatform() == PlatformManager::Windows) {
        // Windows specific: handle DPI scaling
        setAttribute(Qt::WA_NativeWindow);
        
        // Enable acrylic blur if supported
        #ifdef Q_OS_WIN
        if (pm->isWindows10OrGreater()) {
            HWND hwnd = reinterpret_cast<HWND>(winId());
            WindowsIntegration::instance()->enableAcrylicBlur(hwnd);
            
            if (pm->isDarkModeEnabled()) {
                WindowsIntegration::instance()->setDarkTitleBar(hwnd);
            }
        }
        #endif
    }

    // Qt6: QDesktopWidget removed; union all screen geometries for a "virtual desktop".
    QRect screenGeometry;
    for (QScreen *screen : QGuiApplication::screens()) {
        if (!screen) continue;
        screenGeometry = screenGeometry.united(screen->geometry());
    }
    if (screenGeometry.isNull()) {
        if (QScreen *primary = QGuiApplication::primaryScreen()) {
            screenGeometry = primary->geometry();
        }
    }
    setGeometry(screenGeometry);

    m_originalScreen = grabScreen();

    setFocusPolicy(Qt::StrongFocus);
    setFocus();

    showFullScreen();

    qDebug() << "Capture overlay shown. Mode:"
             << (m_mode == ModeSelector::FreeDrawMode ? "Free Draw" : "Precision")
             << "on platform:" << pm->platformName();
}

void CaptureOverlay::setupFreeDrawMode()
{
    // Create rubber band for selection.
    m_rubberBand = new SelectionRubberBand(QRubberBand::Rectangle, this);
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));

    showNotification("Free Draw Mode - Click and drag to select area");
}

void CaptureOverlay::setupPrecisionMode()
{
    m_waitingForDimensions = true;
    m_rubberBand = nullptr;

    showNotification("Precision Mode - Please enter your desired dimensions");

    // Use a short delay to let the overlay finish showing.
    QTimer::singleShot(100, [this]() {
        if (m_dimensionDialog) {
            m_dimensionDialog->exec();
        }
    });
}

void CaptureOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.drawPixmap(0, 0, m_originalScreen);
    const int opacity = m_settings->overlayOpacity();
    painter.fillRect(rect(), QColor(0, 0, 0, opacity));

    // Clear selection in whichever mode is active.
    if (m_mode == ModeSelector::FreeDrawMode && m_rubberBand && !m_rubberBand->isHidden()) {
        const QRect selectionRect = m_rubberBand->geometry();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);

        QPen pen(Qt::cyan, 2, Qt::SolidLine);
        painter.setPen(pen);
        painter.drawRect(selectionRect);
    } else if (m_mode == ModeSelector::PrecisionMode && m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        const QRect selectionRect = m_fixedRubberBand->getSelectionRect();
        painter.drawPixmap(selectionRect, m_originalScreen, selectionRect);

        QPen pen(Qt::cyan, 2, Qt::SolidLine);
        painter.setPen(pen);
        painter.drawRect(selectionRect);
    }

    drawInfoText(painter);
}

void CaptureOverlay::drawInfoText(QPainter &painter)
{
    QStringList instructions;

    if (m_waitingForDimensions) {
        instructions << "PRECISION MODE - Waiting for dimensions";
        instructions << "Enter width and height in the dialog";
        instructions << "Esc: Cancel";
    } else if (m_mode == ModeSelector::PrecisionMode) {
        instructions << "PRECISION MODE";
        instructions << "Drag the box to position";
        instructions << "↑↓←→: Nudge • Shift+Arrow: Faster nudge";
        instructions << "F3: Change dimensions • Enter: Capture • Esc: Cancel";
    } else {
        if (m_selecting) {
            instructions << "Release mouse to select area";
        } else {
            instructions << "FREE DRAW MODE";
            instructions << "Click and drag to select area";
        }
        instructions << "Enter: Capture • Esc: Cancel";
    }

    QFont font("Arial", 10);
    painter.setFont(font);

    int y = 10;
    for (const QString &line : instructions) {
        QRect textRect(10, y, 600, 25);
        painter.fillRect(textRect, QColor(0, 0, 0, 200));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, line);
        y += 28;
    }
}

QPixmap CaptureOverlay::grabScreen()
{
    // Preserve existing behavior: capture from the primary screen.
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    if (!primaryScreen) return QPixmap();
    return primaryScreen->grabWindow(0);
}

void CaptureOverlay::mousePressEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode) {
        event->ignore();
        return;
    }

    if (m_waitingForDimensions) {
        event->ignore();
        return;
    }

    if (event->button() == Qt::LeftButton && m_rubberBand) {
        m_startPoint = event->pos();
        m_rubberBand->setGeometry(QRect(m_startPoint, QSize()));
        m_rubberBand->show();
        m_selecting = true;
    }
}

void CaptureOverlay::mouseMoveEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting || !m_rubberBand) {
        event->ignore();
        return;
    }

    m_endPoint = event->pos();
    const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
    m_rubberBand->setGeometry(selectionRect);
    m_rubberBand->setDimensions(selectionRect.width(), selectionRect.height());
    m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    update();
}

void CaptureOverlay::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_mode != ModeSelector::FreeDrawMode || !m_selecting) {
        event->ignore();
        return;
    }

    if (event->button() == Qt::LeftButton && m_selecting) {
        m_selecting = false;
        m_endPoint = event->pos();

        const QRect selectionRect = QRect(m_startPoint, m_endPoint).normalized();
        if (selectionRect.width() > 5 && selectionRect.height() > 5) {
        captureSelection();
        return;
        } else {
            m_rubberBand->hide();
            update();
        }
    }
}

void CaptureOverlay::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        cancelCapture();
        return;
    }

    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        captureSelection();
        return;
    }

    if (event->key() == Qt::Key_F3 && m_mode == ModeSelector::PrecisionMode) {
        showDimensionInput();
        return;
    }
}

void CaptureOverlay::captureSelection()
{
    QRect selectionRect;

    if (m_mode == ModeSelector::PrecisionMode &&
        m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        selectionRect = m_fixedRubberBand->getSelectionRect();
    } else if (m_mode == ModeSelector::FreeDrawMode &&
               m_rubberBand && !m_rubberBand->isHidden()) {
        selectionRect = m_rubberBand->geometry();
    } else {
        if (m_waitingForDimensions) {
            showNotification("Please enter dimensions first");
        } else {
            showNotification("No area selected");
        }
        return;
    }

    const QPixmap capture = m_originalScreen.copy(selectionRect);
    if (!capture.isNull()) {
        if (m_settings->autoCopyToClipboard()) {
            ScreenCapture::copyToClipboard(capture);
        }

        if (m_settings->autoSave()) {
            const QString savePath = m_settings->saveLocation();
            const QString timestamp = QDateTime::currentDateTime().toString(m_settings->filenamePattern());
            const QString filename = QString("%1/%2.png").arg(savePath, timestamp);
            ScreenCapture::saveToFile(capture, filename);
        }

        qDebug() << "Captured region:" << selectionRect;
    }

    close();
}

void CaptureOverlay::cancelCapture()
{
    qDebug() << "Capture cancelled";
    close();
}

void CaptureOverlay::onUnitChanged(Unit newUnit)
{
    m_currentUnit = newUnit;

    m_settings->setDefaultUnit(newUnit);
    m_settings->sync();

    if (m_rubberBand && !m_rubberBand->isHidden()) {
        m_rubberBand->setUnit(m_unitConverter->unitToString(m_currentUnit));
    }

    if (m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
        m_fixedRubberBand->setUnit(m_currentUnit);
    }
}

void CaptureOverlay::showDimensionInput()
{
    if (m_mode == ModeSelector::PrecisionMode && m_dimensionDialog) {
        // If we have an existing selection, use its dimensions.
        if (m_fixedRubberBand && !m_fixedRubberBand->isHidden()) {
            const QRect rect = m_fixedRubberBand->getSelectionRect();
            m_dimensionDialog->setInitialDimensions(rect.width(), rect.height(), Unit::Pixels);
        }
        m_dimensionDialog->exec();
    }
}

void CaptureOverlay::onDimensionsAccepted(double width, double height, Unit unit, bool keepAspectRatio)
{
    Q_UNUSED(keepAspectRatio);

    m_waitingForDimensions = false;

    if (!m_fixedRubberBand) {
        m_fixedRubberBand = new FixedSizeRubberBand(this);
    }

    m_fixedRubberBand->setDimensions(width, height, unit);
    m_fixedRubberBand->show();

    if (m_unitSelector) {
        m_unitSelector->setCurrentUnit(unit);
    }

    showNotification(QString("Fixed size box created: %1 × %2 %3")
                     .arg(width)
                     .arg(height)
                     .arg(m_unitConverter->unitToString(unit)));
}

void CaptureOverlay::showNotification(const QString &message)
{
    qDebug() << "Notification:" << message;
}
#endif

