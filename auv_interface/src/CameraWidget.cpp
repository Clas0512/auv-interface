#include "CameraWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QtMath>
#include <random>

CameraWidget::CameraWidget(QWidget *parent)
    : QWidget(parent)
    , m_frameTimer(new QTimer(this))
    , m_frameCounter(0)
{
    setMinimumSize(640, 480);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // Initialize bubble positions
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    
    for (int i = 0; i < 10; ++i) {
        m_bubblePositions[i][0] = dist(rng);
        m_bubblePositions[i][1] = dist(rng);
    }
    
    // Initialize fish positions
    for (int i = 0; i < 5; ++i) {
        m_fishPositions[i][0] = dist(rng);
        m_fishPositions[i][1] = dist(rng);
        m_fishPositions[i][2] = dist(rng) * 6.28f;
    }
    
    connect(m_frameTimer, &QTimer::timeout, this, &CameraWidget::updateFrame);
}

CameraWidget::~CameraWidget() {
    stopCamera();
}

void CameraWidget::startCamera() {
    m_frameTimer->start(33); // ~30 FPS
}

void CameraWidget::stopCamera() {
    m_frameTimer->stop();
}

void CameraWidget::updateFrame() {
    m_frameCounter++;
    generateDummyFrame();
    update();
}

void CameraWidget::generateDummyFrame() {
    int w = width();
    int h = height();
    
    if (w <= 0 || h <= 0) return;
    
    m_currentFrame = QImage(w, h, QImage::Format_RGB32);
    QPainter painter(&m_currentFrame);
    
    // Deep ocean gradient background
    QLinearGradient gradient(0, 0, 0, h);
    gradient.setColorAt(0.0, QColor(0, 40, 80));
    gradient.setColorAt(0.5, QColor(0, 60, 100));
    gradient.setColorAt(1.0, QColor(0, 30, 60));
    painter.fillRect(rect(), gradient);
    
    // Add some underwater "dust" particles
    painter.setPen(Qt::NoPen);
    std::mt19937 rng(m_frameCounter);
    std::uniform_int_distribution<int> xDist(0, w);
    std::uniform_int_distribution<int> yDist(0, h);
    std::uniform_int_distribution<int> alphaDist(30, 80);
    
    for (int i = 0; i < 100; ++i) {
        int x = xDist(rng);
        int y = yDist(rng);
        int alpha = alphaDist(rng);
        painter.setBrush(QColor(200, 220, 240, alpha));
        painter.drawEllipse(x, y, 2, 2);
    }
    
    // Draw rising bubbles
    painter.setBrush(QColor(255, 255, 255, 120));
    for (int i = 0; i < 10; ++i) {
        float bx = m_bubblePositions[i][0] * w;
        float by = m_bubblePositions[i][1] * h - (m_frameCounter * (2 + i * 0.5f)) / 10.0f;
        
        // Wrap around
        while (by < 0) by += h;
        
        int size = 4 + i % 4;
        painter.drawEllipse(QPointF(bx, by), size, size);
    }
    
    // Draw simulated fish/sea life silhouettes
    painter.setBrush(QColor(10, 20, 40, 200));
    for (int i = 0; i < 5; ++i) {
        float phase = m_fishPositions[i][2] + m_frameCounter * 0.02f;
        float fx = m_fishPositions[i][0] * w + qSin(phase) * 30;
        float fy = m_fishPositions[i][1] * h + qCos(phase * 0.7f) * 20;
        
        // Draw simple fish shape
        QPainterPath fishPath;
        fishPath.moveTo(fx + 15, fy);
        fishPath.lineTo(fx - 10, fy - 6);
        fishPath.lineTo(fx - 10, fy + 6);
        fishPath.closeSubpath();
        painter.drawPath(fishPath);
    }
    
    // Add scanlines effect
    painter.setPen(QColor(0, 0, 0, 20));
    for (int y = 0; y < h; y += 4) {
        painter.drawLine(0, y, w, y);
    }
    
    // Add vignette effect
    QRadialGradient vignette(w/2, h/2, qMax(w, h) * 0.7);
    vignette.setColorAt(0.0, QColor(0, 0, 0, 0));
    vignette.setColorAt(1.0, QColor(0, 0, 20, 100));
    painter.fillRect(rect(), vignette);
}

void CameraWidget::setMovementDirection(double forward, double lateral) {
    m_movementForward = forward;
    m_movementLateral = lateral;
}

void CameraWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    
    if (!m_currentFrame.isNull()) {
        // Apply rotation and offset transformations
        painter.translate(width() / 2 + m_offsetX, height() / 2 + m_offsetY);
        painter.rotate(m_rotation);
        painter.translate(-width() / 2, -height() / 2);
        
        // Scale image to fit while maintaining aspect ratio
        QRect targetRect = rect();
        QImage scaled = m_currentFrame.scaled(targetRect.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        
        // Center the image
        int x = (targetRect.width() - scaled.width()) / 2;
        int y = (targetRect.height() - scaled.height()) / 2;
        
        painter.drawImage(x, y, scaled);
    } else {
        painter.fillRect(rect(), Qt::black);
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "Camera Feed - Initializing...");
    }
}

void CameraWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    generateDummyFrame();
}
