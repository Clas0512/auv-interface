#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <memory>

class CameraWidget;
class ReticleOverlay;
class DVLWidget;
class PressureWidget;
class SensorDataSimulator;
class ThrusterController;
class KeyboardLogsWidget;
class CompassWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void updateSensorData();
    void onSensorSelected(int index);
    void onAccelerationSpeedChanged(double value);

private:
    void setupUI();
    void setupStyle();
    void setupSensorSelector();
    void updateThrusterControls();

    CameraWidget *m_cameraWidget;
    ReticleOverlay *m_reticleOverlay;
    DVLWidget *m_dvlWidget;
    PressureWidget *m_pressureWidget;
    KeyboardLogsWidget *m_keyboardLogsWidget;
    CompassWidget *m_compassWidget;
    QComboBox *m_sensorSelector;
    QDoubleSpinBox *m_accelerationSpeedSpinBox;
    
    SensorDataSimulator *m_sensorSimulator;
    ThrusterController *m_thrusterController;
    QTimer *m_updateTimer;
    
    // WASD controls - velocity
    bool m_forwardPressed = false;      // W
    bool m_backwardPressed = false;     // S
    bool m_leftPressed = false;         // A
    bool m_rightPressed = false;        // D
    
    // Arrow keys - heading (yaw)
    bool m_arrowLeftPressed = false;    // Left arrow
    bool m_arrowRightPressed = false;   // Right arrow
    
    // Vertical controls
    bool m_upPressed = false;           // Up arrow or Q
    bool m_downPressed = false;         // Down arrow or E
};
