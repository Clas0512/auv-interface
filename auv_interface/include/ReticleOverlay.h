#pragma once

#include <QWidget>

class ReticleOverlay : public QWidget {
    Q_OBJECT

public:
    explicit ReticleOverlay(QWidget *parent = nullptr);

    void setAltitude(double altitude);
    void setHeading(double heading);
    void setPitch(double pitch);
    void setRoll(double roll);
    void setDepth(double depth);
    
    // Thruster-induced offset
    void setHeadingOffset(double offset) { m_headingOffset = offset; }
    void setPositionOffset(double x, double y) { m_offsetX = x; m_offsetY = y; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void drawAxes(QPainter &painter);
    void drawReticle(QPainter &painter);
    void drawAltitudeIndicator(QPainter &painter);
    void drawHeadingIndicator(QPainter &painter);
    void drawAttitudeIndicator(QPainter &painter);

    double m_altitude = 0.0;      // meters above seafloor
    double m_heading = 0.0;       // degrees (0-360)
    double m_pitch = 0.0;         // degrees
    double m_roll = 0.0;          // degrees
    double m_depth = 0.0;         // meters below sea level
    
    // Thruster feedback offsets
    double m_headingOffset = 0.0; // Additional rotation from thrusters
    double m_offsetX = 0.0;       // Position offset X
    double m_offsetY = 0.0;       // Position offset Y
};
