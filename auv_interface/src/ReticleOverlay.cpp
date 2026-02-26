#include "ReticleOverlay.h"
#include <QPainter>
#include <QtMath>

ReticleOverlay::ReticleOverlay(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

void ReticleOverlay::setAltitude(double altitude) {
    m_altitude = altitude;
}

void ReticleOverlay::setHeading(double heading) {
    m_heading = heading;
    while (m_heading < 0) m_heading += 360;
    while (m_heading >= 360) m_heading -= 360;
}

void ReticleOverlay::setPitch(double pitch) {
    m_pitch = pitch;
}

void ReticleOverlay::setRoll(double roll) {
    m_roll = roll;
}

void ReticleOverlay::setDepth(double depth) {
    m_depth = depth;
}

void ReticleOverlay::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    drawAxes(painter);
    drawReticle(painter);
    drawAltitudeIndicator(painter);
    drawHeadingIndicator(painter);
    drawAttitudeIndicator(painter);
}

void ReticleOverlay::drawAxes(QPainter &painter) {
    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    
    QPen pen(QColor(0, 255, 128, 80));
    pen.setWidth(1);
    painter.setPen(pen);
    
    // Draw crosshair axes
    int axisLength = qMin(w, h) / 3;
    
    // X axis (horizontal)
    painter.drawLine(cx - axisLength, cy, cx + axisLength, cy);
    
    // Y axis (vertical)
    painter.drawLine(cx, cy - axisLength, cx, cy + axisLength);
    
    // Draw axis labels
    painter.setPen(QColor(0, 255, 128, 100));
    QFont font = painter.font();
    font.setPointSize(10);
    font.setBold(true);
    painter.setFont(font);
    
    painter.drawText(cx + axisLength + 5, cy + 4, "X");
    painter.drawText(cx - 4, cy - axisLength - 8, "Y");
}

void ReticleOverlay::drawReticle(QPainter &painter) {
    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    
    // Main reticle circle
    QPen pen(QColor(0, 255, 128, 80));
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    
    int radius = qMin(w, h) / 4;
    painter.drawEllipse(QPoint(cx, cy), radius, radius);
    
    // Inner circle
    pen.setWidth(1);
    pen.setColor(QColor(0, 255, 128, 60));
    painter.setPen(pen);
    painter.drawEllipse(QPoint(cx, cy), radius / 2, radius / 2);
    
    // Crosshair lines extending from center
    pen.setColor(QColor(0, 255, 128, 70));
    pen.setWidth(1);
    painter.setPen(pen);
    
    int tickSize = 10;
    // Top tick
    painter.drawLine(cx, cy - radius, cx, cy - radius - tickSize);
    // Bottom tick
    painter.drawLine(cx, cy + radius, cx, cy + radius + tickSize);
    // Left tick
    painter.drawLine(cx - radius, cy, cx - radius - tickSize, cy);
    // Right tick
    painter.drawLine(cx + radius, cy, cx + radius + tickSize, cy);
    
    // Corner brackets
    int bracketSize = 20;
    int offset = radius + 15;
    
    pen.setColor(QColor(0, 255, 128, 80));
    pen.setWidth(2);
    painter.setPen(pen);
    
    // Top-left bracket
    painter.drawLine(cx - offset, cy - offset, cx - offset + bracketSize, cy - offset);
    painter.drawLine(cx - offset, cy - offset, cx - offset, cy - offset + bracketSize);
    
    // Top-right bracket
    painter.drawLine(cx + offset, cy - offset, cx + offset - bracketSize, cy - offset);
    painter.drawLine(cx + offset, cy - offset, cx + offset, cy - offset + bracketSize);
    
    // Bottom-left bracket
    painter.drawLine(cx - offset, cy + offset, cx - offset + bracketSize, cy + offset);
    painter.drawLine(cx - offset, cy + offset, cx - offset, cy + offset - bracketSize);
    
    // Bottom-right bracket
    painter.drawLine(cx + offset, cy + offset, cx + offset - bracketSize, cy + offset);
    painter.drawLine(cx + offset, cy + offset, cx + offset, cy + offset - bracketSize);
}

void ReticleOverlay::drawAltitudeIndicator(QPainter &painter) {
    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    int radius = qMin(w, h) / 4;
    
    // Draw altitude text in center
    QFont font = painter.font();
    font.setPointSize(14);
    font.setBold(true);
    painter.setFont(font);
    
    QString altText = QString::number(m_altitude, 'f', 1) + " m";
    
    // Background for text
    QFontMetrics fm(font);
    QRect textRect = fm.boundingRect(altText);
    textRect.adjust(-8, -4, 8, 4);
    textRect.moveCenter(QPoint(cx, cy));
    
    painter.fillRect(textRect, QColor(0, 0, 0, 150));
    
    // Draw text
    painter.setPen(QColor(0, 255, 255, 255));
    painter.drawText(textRect, Qt::AlignCenter, altText);
    
    // Altitude label above
    font.setPointSize(10);
    painter.setFont(font);
    painter.setPen(QColor(0, 255, 255, 200));
    painter.drawText(cx - 30, cy - 25, 60, 20, Qt::AlignCenter, "ALTITUDE");
}

void ReticleOverlay::drawHeadingIndicator(QPainter &painter) {
    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    
    // Draw heading label at top center
    QFont font = painter.font();
    font.setPointSize(9);
    painter.setFont(font);
    painter.setPen(QColor(0, 200, 255, 200));
    painter.drawText(cx - 40, 25, 80, 20, Qt::AlignCenter, "HEADING");
    
    // Draw heading value below label
    QString headingText = QString::number(m_heading, 'f', 1) + "°";
    font.setPointSize(16);
    font.setBold(true);
    painter.setFont(font);
    
    QFontMetrics fm(font);
    QRect textRect = fm.boundingRect(headingText);
    textRect.adjust(-12, -6, 12, 6);
    textRect.moveCenter(QPoint(cx, 55));
    
    // Text without background
    painter.setPen(QColor(255, 255, 255, 255));
    painter.drawText(textRect, Qt::AlignCenter, headingText);
    
    // Draw cardinal directions
    int radius = qMin(w, h) / 4;
    font.setPointSize(12);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(QColor(255, 80, 80, 120));  // Red and transparent
    
    // Calculate positions based on heading
    double headingRad = qDegreesToRadians(m_heading);
    
    QString directions[] = {"N", "E", "S", "W"};
    double angles[] = {0, 90, 180, 270};
    
    for (int i = 0; i < 4; ++i) {
        double angle = qDegreesToRadians(angles[i]) - headingRad;
        int x = cx + int(radius * 1.3 * qSin(angle));
        int y = cy - int(radius * 1.3 * qCos(angle));
        
        painter.drawText(x - 10, y - 10, 20, 20, Qt::AlignCenter, directions[i]);
    }
}

void ReticleOverlay::drawAttitudeIndicator(QPainter &painter) {
    int w = width();
    int h = height();
    int cx = w / 2;
    int cy = h / 2;
    
    // Draw pitch and roll indicators at bottom
    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    
    int startY = h - 80;
    
    // Pitch text
    painter.setPen(QColor(0, 255, 200, 220));
    painter.drawText(cx - 90, startY, 80, 25, Qt::AlignCenter, 
                     QString("P: %1°").arg(m_pitch, 0, 'f', 1));
    
    // Roll text
    painter.drawText(cx + 10, startY, 80, 25, Qt::AlignCenter, 
                     QString("R: %1°").arg(m_roll, 0, 'f', 1));
    
    // Depth indicator at bottom center
    painter.setPen(QColor(255, 255, 255, 255));
    painter.drawText(cx - 60, startY + 35, 120, 25, Qt::AlignCenter, 
                     QString("DEPTH: %1 m").arg(m_depth, 0, 'f', 1));
}
