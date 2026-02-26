#include "ThrusterController.h"
#include <QtMath>

ThrusterController::ThrusterController(QObject *parent)
    : QObject(parent)
{
}

void ThrusterController::setForwardThrust(double value) {
    m_forwardThrust = qBound(-1.0, value, 1.0);
    emit thrustersChanged();
}

void ThrusterController::setLateralThrust(double value) {
    m_lateralThrust = qBound(-1.0, value, 1.0);
    emit thrustersChanged();
}

void ThrusterController::setVerticalThrust(double value) {
    m_verticalThrust = qBound(-1.0, value, 1.0);
    emit thrustersChanged();
}

void ThrusterController::setYawRate(double value) {
    m_yawRate = qBound(-1.0, value, 1.0);
    emit thrustersChanged();
}

double ThrusterController::getVelocityX() const {
    return m_velocityX;
}

double ThrusterController::getVelocityY() const {
    return m_velocityY;
}

double ThrusterController::getVelocityZ() const {
    return m_velocityZ;
}

double ThrusterController::getHeadingRate() const {
    return m_yawRate * 30.0;  // Max 30 degrees per second
}

void ThrusterController::setMaxVelocity(double velocity) {
    m_maxVelocity = qBound(0.1, velocity, 20.0);  // Increased to 20.0 m/s
}

void ThrusterController::setAcceleration(double acceleration) {
    m_accelerationRate = qBound(0.1, acceleration, 10.0);  // Increased to 10.0 m/s²
}

void ThrusterController::update(double deltaTime) {
    // Update heading first (so we can use it for thrust transformation)
    m_heading += m_yawRate * 30.0 * deltaTime;
    while (m_heading < 0) m_heading += 360;
    while (m_heading >= 360) m_heading -= 360;
    
    // Calculate target velocities in body-relative coordinates
    // Forward thrust (W key) and lateral thrust (A/D keys) are relative to submarine heading
    double forwardSpeed = m_forwardThrust * m_maxVelocity;
    double lateralSpeed = m_lateralThrust * m_maxVelocity;
    
    // Transform body-relative velocities to world coordinates based on heading
    double headingRad = m_heading * M_PI / 180.0;
    double targetVx = forwardSpeed * cos(headingRad) - lateralSpeed * sin(headingRad);
    double targetVy = forwardSpeed * sin(headingRad) + lateralSpeed * cos(headingRad);
    double targetVz = m_verticalThrust * m_maxVelocity;

    // Smooth acceleration
    m_velocityX += (targetVx - m_velocityX) * m_accelerationRate * deltaTime;
    m_velocityY += (targetVy - m_velocityY) * m_accelerationRate * deltaTime;
    m_velocityZ += (targetVz - m_velocityZ) * m_accelerationRate * deltaTime;

    // Apply drag
    m_velocityX *= DRAG;
    m_velocityY *= DRAG;
    m_velocityZ *= DRAG;

    // Update camera offsets for visual feedback
    // Camera lags behind movement to simulate inertia
    double targetOffsetX = -m_velocityY * 10.0;  // Lateral movement shifts camera
    double targetOffsetY = -m_velocityX * 10.0;  // Forward movement shifts camera
    double targetRotation = -m_yawRate * 5.0;    // Rotation tilts camera

    m_cameraOffsetX += (targetOffsetX - m_cameraOffsetX) * 2.0 * deltaTime;
    m_cameraOffsetY += (targetOffsetY - m_cameraOffsetY) * 2.0 * deltaTime;
    m_cameraRotation += (targetRotation - m_cameraRotation) * 2.0 * deltaTime;

    // Clamp camera offsets
    m_cameraOffsetX = qBound(-MAX_CAMERA_OFFSET, m_cameraOffsetX, MAX_CAMERA_OFFSET);
    m_cameraOffsetY = qBound(-MAX_CAMERA_OFFSET, m_cameraOffsetY, MAX_CAMERA_OFFSET);
    m_cameraRotation = qBound(-10.0, m_cameraRotation, 10.0);
}