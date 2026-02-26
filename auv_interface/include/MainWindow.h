#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTabWidget>
#include <memory>

class CameraWidget;
class ReticleOverlay;
class DVLWidget;
class PressureWidget;
class SensorDataSimulator;
class ThrusterController;
class KeyboardLogsWidget;
class CompassWidget;
class SettingsPage;
class DatabaseManager;
class RestAPIServer;
class NavigationMapWidget;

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

private:
    void setupUI();
    void setupStyle();
    void setupSensorSelector();
    void setupMainPage();
    void updateThrusterControls();

    // Main page widgets
    CameraWidget *m_cameraWidget;
    ReticleOverlay *m_reticleOverlay;
    DVLWidget *m_dvlWidget;
    PressureWidget *m_pressureWidget;
    CompassWidget *m_compassWidget;
    NavigationMapWidget *m_navigationMap;
    QComboBox *m_sensorSelector;
    
    // Settings page
    SettingsPage *m_settingsPage;
    KeyboardLogsWidget *m_keyboardLogsWidget;
    
    // Tab widget
    QTabWidget *m_tabWidget;
    
    SensorDataSimulator *m_sensorSimulator;
    ThrusterController *m_thrusterController;
    QTimer *m_updateTimer;
    
    // Database and REST API
    DatabaseManager *m_dbManager;
    RestAPIServer *m_restServer;
    
    // Navigation tracking
    double m_navigationX = 0.0;
    double m_navigationY = 0.0;
    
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
