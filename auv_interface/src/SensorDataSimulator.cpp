#include "SensorDataSimulator.h"
#include <QtMath>

SensorDataSimulator::SensorDataSimulator(QObject *parent)
    : QObject(parent)
    , m_rng(std::random_device{}())
    , m_noise(0.0, 0.1)
{
}

SensorDataSimulator::DVLData SensorDataSimulator::getDVLData() {
    DVLData data;
    data.velocityX = m_velocityX + m_noise(m_rng) * 0.05;
    data.velocityY = m_velocityY + m_noise(m_rng) * 0.05;
    data.velocityZ = m_velocityZ + m_noise(m_rng) * 0.02;
    data.altitude = m_baseAltitude + m_noise(m_rng) * 0.5;
    data.status = "OK";
    return data;
}

SensorDataSimulator::PressureData SensorDataSimulator::getPressureData() {
    PressureData data;
    // Pressure increases ~1 bar per 10 meters of depth
    // P = P0 + ρgh, where ρ ≈ 1025 kg/m³ for seawater
    double pressureAtDepth = 101325 + (m_baseDepth * 10000);  // Approximate
    data.pressure = pressureAtDepth + m_noise(m_rng) * 100;
    data.depth = m_baseDepth + m_noise(m_rng) * 0.1;
    data.temperature = 15.0 - (m_baseDepth * 0.02) + m_noise(m_rng) * 0.5;  // Temperature decreases with depth
    data.status = "OK";
    return data;
}

SensorDataSimulator::NavigationData SensorDataSimulator::getNavigationData() {
    NavigationData data;
    data.heading = m_heading;
    data.pitch = m_pitch;
    data.roll = m_roll;
    data.depth = m_baseDepth;
    return data;
}

void SensorDataSimulator::update() {
    m_updateCounter++;
    
    // Simulate slow changes in heading (circular motion)
    m_heading = 45.0 + 30.0 * qSin(m_updateCounter * 0.01);
    
    // Simulate pitch and roll variations
    m_pitch = 5.0 * qSin(m_updateCounter * 0.02);
    m_roll = 3.0 * qCos(m_updateCounter * 0.015);
    
    // Simulate velocity changes
    m_velocityX = 0.5 + 0.3 * qSin(m_updateCounter * 0.005);
    m_velocityY = 0.2 * qCos(m_updateCounter * 0.008);
    m_velocityZ = -0.1 + 0.05 * qSin(m_updateCounter * 0.01);
    
    // Simulate slow altitude changes (following terrain)
    m_baseAltitude = 15.0 + 5.0 * qSin(m_updateCounter * 0.003);
    
    // Simulate depth changes (diving and surfacing)
    m_baseDepth = 50.0 + 10.0 * qSin(m_updateCounter * 0.002);
}
