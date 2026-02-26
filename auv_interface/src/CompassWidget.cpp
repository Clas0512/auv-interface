#include "CompassWidget.h"
#include <QPainter>
#include <QVBoxLayout>
#include <cmath>

CompassWidget::CompassWidget(QWidget *parent)
    : QWidget(parent)
    , m_titleLabel(nullptr)
    , m_heading(0.0)
{
    setupUI();
    setMinimumSize(200, 220);
    setMaximumWidth(220);
}

void CompassWidget::setupUI() {
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(5);

    m_titleLabel = new QLabel("Compass", this);
    m_titleLabel->setStyleSheet(R"(
        color: #00ffff;
        font-size: 14px;
        font-weight: bold;
    )");
    layout->addWidget(m_titleLabel);

    layout->addStretch();
}

void CompassWidget::setHeading(double heading) {
    m_heading = fmod(heading, 360.0);
    if (m_heading < 0.0) {
        m_heading += 360.0;
    }
    update();
}

void CompassWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    // Calculate compass center and radius based on widget size
    int titleHeight = 30;
    int availableHeight = height() - titleHeight - 20;
    m_radius = std::min(width() - 20, availableHeight) / 2;
    m_centerX = width() / 2;
    m_centerY = titleHeight + 10 + m_radius;
}

void CompassWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
    
    if (m_radius <= 0) {
        resizeEvent(nullptr);
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    drawCompass(painter);
}

void CompassWidget::drawCompass(QPainter &painter) {
    // Draw compass circle
    painter.setPen(QPen(QColor(0, 255, 255), 2));
    painter.setBrush(QBrush(QColor(0, 20, 40, 150)));
    painter.drawEllipse(m_centerX - m_radius, m_centerY - m_radius, 
                        m_radius * 2, m_radius * 2);

    // Draw cardinal directions
    painter.setPen(QPen(QColor(0, 255, 255), 1));
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    
    // N (North) - top
    painter.drawText(m_centerX - 10, m_centerY - m_radius + 15, 20, 20, 
                     Qt::AlignCenter, "N");
    
    // S (South) - bottom
    painter.drawText(m_centerX - 10, m_centerY + m_radius - 25, 20, 20, 
                     Qt::AlignCenter, "S");
    
    // E (East) - right
    painter.drawText(m_centerX + m_radius - 25, m_centerY - 10, 20, 20, 
                     Qt::AlignCenter, "E");
    
    // W (West) - left
    painter.drawText(m_centerX - m_radius + 5, m_centerY - 10, 20, 20, 
                     Qt::AlignCenter, "W");

    // Draw degree marks around the circle
    painter.setPen(QPen(QColor(0, 200, 200), 1));
    for (int i = 0; i < 360; i += 10) {
        double angle = (i - 90) * M_PI / 180.0;  // Convert to radians, -90 to start from top
        int x1 = m_centerX + (m_radius - 5) * cos(angle);
        int y1 = m_centerY + (m_radius - 5) * sin(angle);
        
        if (i % 30 == 0) {
            int x0 = m_centerX + (m_radius - 15) * cos(angle);
            int y0 = m_centerY + (m_radius - 15) * sin(angle);
            painter.drawLine(x0, y0, x1, y1);
        } else {
            int x0 = m_centerX + (m_radius - 10) * cos(angle);
            int y0 = m_centerY + (m_radius - 10) * sin(angle);
            painter.drawLine(x0, y0, x1, y1);
        }
    }

    // Draw heading line (rotating line from center)
    painter.setPen(QPen(QColor(0, 255, 0), 2));
    double headingRad = (m_heading - 90) * M_PI / 180.0;  // -90 to start from top
    int endX = m_centerX + m_radius * cos(headingRad);
    int endY = m_centerY + m_radius * sin(headingRad);
    painter.drawLine(m_centerX, m_centerY, endX, endY);

    // Draw center dot
    painter.setBrush(QBrush(QColor(0, 255, 0)));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(m_centerX - 4, m_centerY - 4, 8, 8);

    // Draw heading value text
    painter.setPen(QPen(QColor(0, 255, 0), 1));
    painter.setFont(QFont("Arial", 11, QFont::Bold));
    QString headingText = QString::number(static_cast<int>(m_heading)) + "°";
    painter.drawText(m_centerX - 20, m_centerY + m_radius + 15, 40, 20, 
                     Qt::AlignCenter, headingText);
}
