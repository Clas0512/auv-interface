#pragma once

#include <QObject>
#include <random>

class SensorDataSimulator : public QObject {
    Q_OBJECT

public:
    explicit SensorDataSimulator(QObject *parent = nullptr);

    struct DVLData {
        double velocityX;
        double velocityY;
        double velocityZ;
        double altitude;
        QString status;
    };

    struct PressureData {
        double pressure;
        double depth;
        double temperature;
        QString status;
    };

    struct NavigationData {
        double heading;
        double pitch;
        double roll;
        double depth;
    };

    DVLData getDVLData();
    PressureData getPressureData();
    NavigationData getNavigationData();

    void update();

private:
    std::mt19937 m_rng;
    std::normal_distribution<double> m_noise;
    
    // Simulated state
    double m_baseAltitude = 15.0;
    double m_baseDepth = 50.0;
    double m_heading = 0.0;
    double m_pitch = 0.0;
    double m_roll = 0.0;
    double m_velocityX = 0.0;
    double m_velocityY = 0.0;
    double m_velocityZ = 0.0;
    
    int m_updateCounter = 0;
};
