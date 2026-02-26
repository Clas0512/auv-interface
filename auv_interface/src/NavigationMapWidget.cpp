#include "NavigationMapWidget.h"
#include "ThrusterController.h"
#include <QPainter>
#include <QVBoxLayout>
#include <cmath>

NavigationMapWidget::NavigationMapWidget(ThrusterController *thrusterController, QWidget *parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_thrusterController(thrusterController)
    , m_scale(INITIAL_SCALE)
{
    setupUI();
    setMinimumSize(300, 300);
    setMaximumWidth(400);
}

void NavigationMapWidget::setupUI() {
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(5);

    m_titleLabel = new QLabel("Navigation Map", this);
    m_titleLabel->setStyleSheet(R"(
        color: #00ffff;
        font-size: 14px;
        font-weight: bold;
    )");
    layout->addWidget(m_titleLabel);

    layout->addStretch();
}

void NavigationMapWidget::updatePosition(double x, double y, double heading) {
    m_currentX = x;
    m_currentY = y;
    m_currentHeading = heading;
    
    // Add to trail
    MapPosition pos;
    pos.x = x;
    pos.y = y;
    pos.heading = heading;
    
    m_trail.append(pos);
    if (m_trail.size() > MAX_TRAIL_POINTS) {
        m_trail.removeFirst();
    }
    
    update();
}

void NavigationMapWidget::clearTrail() {
    m_trail.clear();
    m_currentX = 0.0;
    m_currentY = 0.0;
    m_currentHeading = 0.0;
    update();
}

void NavigationMapWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    int titleHeight = 30;
    m_mapWidth = width() - 20;
    m_mapHeight = height() - titleHeight - 20;
    m_centerX = width() / 2;
    m_centerY = titleHeight + 10 + m_mapHeight / 2;
}

void NavigationMapWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw map background
    painter.fillRect(10, 30, width() - 20, height() - 40, QColor(0, 20, 40, 150));
    painter.setPen(QPen(QColor(0, 255, 255), 2));
    painter.drawRect(10, 30, width() - 20, height() - 40);
    
    // Draw map components
    drawGrid(painter);
    drawTrail(painter);
    drawSubmarine(painter);
    drawLegend(painter);
}

void NavigationMapWidget::drawGrid(QPainter &painter) {
    painter.setPen(QPen(QColor(0, 100, 100), 1));
    
    // Draw grid lines (10m intervals)
    double gridSpacing = 10.0 * m_scale;
    
    // Vertical lines
    for (double x = -500; x <= 500; x += gridSpacing) {
        int screenX = m_centerX + static_cast<int>(x);
        if (screenX > 10 && screenX < width() - 10) {
            painter.drawLine(screenX, 30, screenX, height() - 10);
        }
    }
    
    // Horizontal lines
    for (double y = -500; y <= 500; y += gridSpacing) {
        int screenY = m_centerY + static_cast<int>(y);
        if (screenY > 30 && screenY < height() - 10) {
            painter.drawLine(10, screenY, width() - 10, screenY);
        }
    }
    
    // Draw origin cross
    painter.setPen(QPen(QColor(0, 255, 100), 2));
    painter.drawLine(m_centerX - 10, m_centerY, m_centerX + 10, m_centerY);
    painter.drawLine(m_centerX, m_centerY - 10, m_centerX, m_centerY + 10);
}

void NavigationMapWidget::drawTrail(QPainter &painter) {
    if (m_trail.size() < 2) return;
    
    painter.setPen(QPen(QColor(0, 200, 100), 1));
    
    for (int i = 1; i < m_trail.size(); ++i) {
        int x1 = m_centerX + static_cast<int>(m_trail[i - 1].x * m_scale);
        int y1 = m_centerY + static_cast<int>(m_trail[i - 1].y * m_scale);
        int x2 = m_centerX + static_cast<int>(m_trail[i].x * m_scale);
        int y2 = m_centerY + static_cast<int>(m_trail[i].y * m_scale);
        
        // Fade older trails
        int alpha = static_cast<int>(255 * i / m_trail.size());
        painter.setPen(QPen(QColor(0, 200, 100, alpha), 1));
        
        if (x1 > 10 && x1 < width() - 10 && y1 > 30 && y1 < height() - 10 &&
            x2 > 10 && x2 < width() - 10 && y2 > 30 && y2 < height() - 10) {
            painter.drawLine(x1, y1, x2, y2);
        }
    }
}

void NavigationMapWidget::drawSubmarine(QPainter &painter) {
    int x = m_centerX + static_cast<int>(m_currentX * m_scale);
    int y = m_centerY + static_cast<int>(m_currentY * m_scale);
    
    if (x < 10 || x > width() - 10 || y < 30 || y > height() - 10) {
        return;
    }
    
    // Draw submarine as a triangle pointing in the direction of heading
    painter.save();
    painter.translate(x, y);
    painter.rotate(m_currentHeading);
    
    // Draw submarine triangle
    QPointF points[3] = {
        QPointF(0, -8),      // Front point
        QPointF(-6, 8),      // Back left
        QPointF(6, 8)        // Back right
    };
    
    painter.setPen(QPen(QColor(0, 255, 0), 2));
    painter.setBrush(QBrush(QColor(0, 255, 0, 100)));
    painter.drawPolygon(points, 3);
    
    // Draw heading line
    painter.setPen(QPen(QColor(0, 255, 0), 2));
    painter.drawLine(0, -8, 0, -15);
    
    painter.restore();
    
    // Draw position coordinates
    painter.setPen(QPen(QColor(0, 255, 0), 1));
    painter.setFont(QFont("Arial", 9));
    QString posText = QString("X:%1 Y:%2").arg(m_currentX, 0, 'f', 1).arg(m_currentY, 0, 'f', 1);
    painter.drawText(x - 30, y + 20, 60, 20, Qt::AlignCenter, posText);
}

void NavigationMapWidget::drawLegend(QPainter &painter) {
    int legendX = 15;
    int legendY = height() - 35;
    
    painter.setFont(QFont("Arial", 9));
    painter.setPen(QPen(QColor(0, 255, 255), 1));
    
    // Scale info
    QString scaleText = QString("Scale: %1 px/m").arg(m_scale, 0, 'f', 1);
    painter.drawText(legendX, legendY, scaleText);
    
    // Trail info
    QString trailText = QString("Trail: %1 pts").arg(m_trail.size());
    painter.drawText(legendX + 150, legendY, trailText);
    
    // Heading info
    QString headingText = QString("Heading: %1°").arg(static_cast<int>(m_currentHeading));
    painter.drawText(legendX, legendY + 15, headingText);
}
