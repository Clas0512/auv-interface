#pragma once

#include <QObject>

class ThrusterController : public QObject {
    Q_OBJECT

public:
    explicit ThrusterController(QObject *parent = nullptr);

    void setForwardThrust(double value);   // -1.0 to 1.0
    void setLateralThrust(double value);   // -1.0 to 1.0 (left/right)
    void setVerticalThrust(double value);  // -1.0 to 1.0 (up/down)
    void setYawRate(double value);         // -1.0 to 1.0 (rotation)

    double getForwardThrust() const { return m_forwardThrust; }
    double getLateralThrust() const { return m_lateralThrust; }
    double getVerticalThrust() const { return m_verticalThrust; }
    double getYawRate() const { return m_yawRate; }

    // Get velocity components based on thruster inputs
    double getVelocityX() const;
    double getVelocityY() const;
    double getVelocityZ() const;
    double getHeadingRate() const;
    double getHeading() const { return m_heading; }

    // Acceleration/velocity settings (in m/s)
    void setMaxVelocity(double velocity);  // Set max velocity in m/s
    double getMaxVelocity() const { return m_maxVelocity; }
    void setAcceleration(double acceleration);  // Set acceleration in m/s^2
    double getAcceleration() const { return m_accelerationRate; }

    void update(double deltaTime);  // Update physics simulation

    // Camera offset for visual feedback
    double getCameraOffsetX() const { return m_cameraOffsetX; }
    double getCameraOffsetY() const { return m_cameraOffsetY; }
    double getCameraRotation() const { return m_cameraRotation; }

signals:
    void thrustersChanged();

private:
    double m_forwardThrust = 0.0;
    double m_lateralThrust = 0.0;
    double m_verticalThrust = 0.0;
    double m_yawRate = 0.0;

    // Simulated velocities
    double m_velocityX = 0.0;
    double m_velocityY = 0.0;
    double m_velocityZ = 0.0;
    double m_heading = 0.0;

    // Camera visual feedback offsets
    double m_cameraOffsetX = 0.0;
    double m_cameraOffsetY = 0.0;
    double m_cameraRotation = 0.0;

    // Physics constants
    static constexpr double DEFAULT_MAX_VELOCITY = 5.0;      // m/s (increased range)
    static constexpr double DEFAULT_ACCELERATION = 2.0;      // m/s^2 (increased range)
    static constexpr double DRAG = 0.9;              // damping factor
    static constexpr double MAX_CAMERA_OFFSET = 30.0; // pixels
    
    double m_maxVelocity = DEFAULT_MAX_VELOCITY;
    double m_accelerationRate = DEFAULT_ACCELERATION;
};