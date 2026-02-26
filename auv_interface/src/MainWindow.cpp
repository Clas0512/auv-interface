#include "MainWindow.h"
#include "CameraWidget.h"
#include "ReticleOverlay.h"
#include "DVLWidget.h"
#include "PressureWidget.h"
#include "SensorDataSimulator.h"
#include "ThrusterController.h"
#include "KeyboardLogsWidget.h"
#include "CompassWidget.h"
#include "SettingsPage.h"
#include "DatabaseManager.h"
#include "RestAPIServer.h"
#include "NavigationMapWidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QFrame>
#include <QResizeEvent>
#include <QKeyEvent>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QTabWidget>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_cameraWidget(nullptr)
    , m_reticleOverlay(nullptr)
    , m_dvlWidget(nullptr)
    , m_pressureWidget(nullptr)
    , m_compassWidget(nullptr)
    , m_navigationMap(nullptr)
    , m_sensorSelector(nullptr)
    , m_settingsPage(nullptr)
    , m_keyboardLogsWidget(nullptr)
    , m_tabWidget(nullptr)
    , m_sensorSimulator(nullptr)
    , m_thrusterController(nullptr)
    , m_updateTimer(nullptr)
    , m_dbManager(nullptr)
    , m_restServer(nullptr)
{
    setWindowTitle("AUV Control Interface");
    resize(1400, 900);
    
    // Enable keyboard focus
    setFocusPolicy(Qt::StrongFocus);
    
    setupUI();
    setupStyle();
    
    // Start sensor simulator
    m_sensorSimulator = new SensorDataSimulator(this);
    
    // Initialize thruster controller
    m_thrusterController = new ThrusterController(this);
    
    // Update timer for sensor data (20 Hz for smoother thruster response)
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &MainWindow::updateSensorData);
    m_updateTimer->start(50); // 20 Hz update rate
    
    // Initialize database with persistent path
    QString dbPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/auv_logs.db";
    QDir dbDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    if (!dbDir.exists()) {
        dbDir.mkpath(".");
    }
    
    m_dbManager = new DatabaseManager(this);
    if (m_dbManager->initialize(dbPath)) {
        qDebug() << "Database initialized successfully at:" << dbPath;
    } else {
        qWarning() << "Failed to initialize database at:" << dbPath;
    }
    
    // Initialize REST API server
    m_restServer = new RestAPIServer(m_dbManager, this);
    if (m_restServer->start(8080)) {
        qDebug() << "REST API server started on port 8080";
    } else {
        qWarning() << "Failed to start REST API server";
    }
    
    // Load existing logs from database into KeyboardLogsWidget
    if (m_keyboardLogsWidget && m_dbManager) {
        m_keyboardLogsWidget->loadLogsFromDatabase(m_dbManager);
    }
    
    // Start camera
    m_cameraWidget->startCamera();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUI() {
    // Create tab widget as central widget
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
    
    // Style the tab widget for better visibility
    m_tabWidget->setStyleSheet(R"(
        QTabWidget::pane {
            border: 2px solid #00ffff;
        }
        QTabBar::tab {
            background-color: rgba(0, 20, 40, 200);
            color: #00ffff;
            padding: 8px 20px;
            margin: 2px;
            border: 2px solid #00ffff;
            border-radius: 4px;
            font-size: 12px;
            font-weight: bold;
            min-width: 100px;
        }
        QTabBar::tab:selected {
            background-color: rgba(0, 100, 150, 255);
            color: #ffffff;
            border: 2px solid #00ff00;
        }
        QTabBar::tab:hover {
            background-color: rgba(0, 60, 100, 255);
        }
    )");
    
    // ===== MAIN PAGE (Tab 1) =====
    setupMainPage();
    
    // ===== SETTINGS PAGE (Tab 2) =====
    m_settingsPage = new SettingsPage(m_thrusterController, this);
    m_tabWidget->addTab(m_settingsPage, "⚙️ Settings");
    m_keyboardLogsWidget = m_settingsPage->getKeyboardLogsWidget();
}

void MainWindow::setupMainPage() {
    // Create main page widget
    auto *mainPageWidget = new QWidget(this);
    m_tabWidget->addTab(mainPageWidget, "📹 Main View");
    
    // Full screen overlay layout - camera covers everything
    auto *overlayLayout = new QVBoxLayout(mainPageWidget);
    overlayLayout->setContentsMargins(0, 0, 0, 0);
    overlayLayout->setSpacing(0);
    
    // Camera widget covers the entire screen
    m_cameraWidget = new CameraWidget(mainPageWidget);
    m_cameraWidget->setGeometry(mainPageWidget->rect());
    overlayLayout->addWidget(m_cameraWidget, 1);
    
    // Reticle overlay on top of camera (full screen)
    m_reticleOverlay = new ReticleOverlay(mainPageWidget);
    m_reticleOverlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_reticleOverlay->setGeometry(mainPageWidget->rect());
    
    // Right panel - Sensor data (floating, transparent, no boxes)
    auto *sensorPanel = new QWidget(mainPageWidget);
    sensorPanel->setGeometry(mainPageWidget->width() - 320, 50, 300, 600);
    sensorPanel->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    
    auto *sensorLayout = new QVBoxLayout(sensorPanel);
    sensorLayout->setSpacing(10);
    sensorLayout->setContentsMargins(0, 0, 0, 0);
    
    // Sensor selector dropdown (transparent style)
    setupSensorSelector();
    sensorLayout->addWidget(m_sensorSelector);
    
    // DVL Widget
    m_dvlWidget = new DVLWidget(sensorPanel);
    m_dvlWidget->setStyleSheet("background: transparent; border: none;");
    sensorLayout->addWidget(m_dvlWidget);
    
    // Pressure Widget
    m_pressureWidget = new PressureWidget(sensorPanel);
    m_pressureWidget->setStyleSheet("background: transparent; border: none;");
    sensorLayout->addWidget(m_pressureWidget);
    
    sensorLayout->addStretch();
    
    // Bottom left panel - Navigation Map
    m_navigationMap = new NavigationMapWidget(m_thrusterController, mainPageWidget);
    m_navigationMap->setGeometry(10, mainPageWidget->height() - 320, 400, 310);
    m_navigationMap->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    m_navigationMap->setStyleSheet("background: transparent; border: none;");
    
    // Bottom right panel - Compass
    m_compassWidget = new CompassWidget(mainPageWidget);
    m_compassWidget->setGeometry(mainPageWidget->width() - 230, mainPageWidget->height() - 280, 220, 270);
    m_compassWidget->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    m_compassWidget->setStyleSheet("background: transparent; border: none;");
}

void MainWindow::setupSensorSelector() {
    m_sensorSelector = new QComboBox(this);
    m_sensorSelector->addItem("All Sensors");
    m_sensorSelector->addItem("DVL Sensor");
    m_sensorSelector->addItem("Pressure Sensor");
    m_sensorSelector->addItem("Camera Feed");
    m_sensorSelector->addItem("Navigation");
    m_sensorSelector->setStyleSheet(R"(
        QComboBox {
            background: transparent;
            color: #00ffff;
            border: none;
            padding: 5px;
            min-width: 150px;
            font-size: 12px;
        }
        QComboBox::drop-down {
            border: none;
            width: 20px;
        }
        QComboBox QAbstractItemView {
            background-color: rgba(0, 20, 40, 220);
            color: #00ffff;
            selection-background-color: #1e3a5f;
            border: none;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 5px solid #00ffff;
            width: 0;
            height: 0;
        }
    )");
    connect(m_sensorSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSensorSelected);
}

void MainWindow::setupStyle() {
    setStyleSheet(R"(
        QMainWindow {
            background-color: #000000;
        }
        QWidget {
            background: transparent;
        }
        QFrame {
            background: transparent;
            border: none;
        }
    )");
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    bool thrustChanged = false;
    QString keyName;
    
    switch (event->key()) {
    case Qt::Key_W:
        m_forwardPressed = true;
        thrustChanged = true;
        keyName = "W";
        break;
    case Qt::Key_S:
        m_backwardPressed = true;
        thrustChanged = true;
        keyName = "S";
        break;
    case Qt::Key_A:
        m_leftPressed = true;
        thrustChanged = true;
        keyName = "A";
        break;
    case Qt::Key_D:
        m_rightPressed = true;
        thrustChanged = true;
        keyName = "D";
        break;
    case Qt::Key_Up:
        m_upPressed = true;
        thrustChanged = true;
        keyName = "UP";
        break;
    case Qt::Key_Down:
        m_downPressed = true;
        thrustChanged = true;
        keyName = "DOWN";
        break;
    case Qt::Key_Left:
        // Left arrow = turn left (negative yaw)
        m_arrowLeftPressed = true;
        thrustChanged = true;
        keyName = "LEFT";
        break;
    case Qt::Key_Right:
        // Right arrow = turn right (positive yaw)
        m_arrowRightPressed = true;
        thrustChanged = true;
        keyName = "RIGHT";
        break;
    case Qt::Key_Q:
        m_upPressed = true;
        thrustChanged = true;
        keyName = "Q";
        break;
    case Qt::Key_E:
        m_downPressed = true;
        thrustChanged = true;
        keyName = "E";
        break;
    default:
        QMainWindow::keyPressEvent(event);
        return;
    }
    
    // Log the key press to both UI and database
    if (!keyName.isEmpty()) {
        if (m_keyboardLogsWidget) {
            m_keyboardLogsWidget->addLog(keyName);
        }
        // Also log to database
        if (m_dbManager) {
            m_dbManager->addLog(keyName, "Key press event");
        }
    }
    
    if (thrustChanged && m_thrusterController) {
        updateThrusterControls();
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event) {
    bool thrustChanged = false;
    
    switch (event->key()) {
    case Qt::Key_W:
        m_forwardPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_S:
        m_backwardPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_A:
        m_leftPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_D:
        m_rightPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_Up:
        m_upPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_Down:
        m_downPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_Left:
        m_arrowLeftPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_Right:
        m_arrowRightPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_Q:
        m_upPressed = false;
        thrustChanged = true;
        break;
    case Qt::Key_E:
        m_downPressed = false;
        thrustChanged = true;
        break;
    default:
        QMainWindow::keyReleaseEvent(event);
        return;
    }
    
    if (thrustChanged && m_thrusterController) {
        updateThrusterControls();
    }
}

void MainWindow::updateThrusterControls() {
    if (!m_thrusterController) return;
    
    // WASD controls velocity
    // W = forward, S = backward
    double forward = 0.0;
    if (m_forwardPressed) forward += 1.0;
    if (m_backwardPressed) forward -= 1.0;
    
    // A/D = lateral (strafe left/right)
    double lateral = 0.0;
    if (m_leftPressed) lateral -= 1.0;
    if (m_rightPressed) lateral += 1.0;
    
    // Arrow keys control heading (yaw/rotation)
    // Left/Right arrows = turn left/right
    double yaw = 0.0;
    if (m_arrowLeftPressed) yaw -= 1.0;
    if (m_arrowRightPressed) yaw += 1.0;
    
    // Up/Down arrows or Q/E = vertical thrust
    double vertical = 0.0;
    if (m_upPressed) vertical += 1.0;
    if (m_downPressed) vertical -= 1.0;
    
    m_thrusterController->setForwardThrust(forward);
    m_thrusterController->setLateralThrust(lateral);
    m_thrusterController->setVerticalThrust(vertical);
    m_thrusterController->setYawRate(yaw);
}

void MainWindow::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event);
    
    // Update camera to fill the entire window
    if (m_cameraWidget) {
        m_cameraWidget->setGeometry(rect());
    }
    
    // Update reticle overlay to fill the entire window
    if (m_reticleOverlay) {
        m_reticleOverlay->setGeometry(rect());
    }
    
    // Reposition sensor panel to top right
    if (m_dvlWidget && m_dvlWidget->parentWidget()) {
        auto *sensorPanel = m_dvlWidget->parentWidget();
        sensorPanel->setGeometry(width() - 320, 50, 300, height() - 100);
    }
    
    // Reposition keyboard logs to bottom left
    if (m_keyboardLogsWidget) {
        m_keyboardLogsWidget->setGeometry(10, height() - 260, 250, 250);
    }
    
    // Reposition navigation map to bottom left
    if (m_navigationMap) {
        m_navigationMap->setGeometry(10, height() - 320, 400, 310);
    }
    
    // Reposition compass to bottom right
    if (m_compassWidget) {
        m_compassWidget->setGeometry(width() - 230, height() - 280, 220, 270);
    }
}

void MainWindow::updateSensorData() {
    // Update thruster physics
    if (m_thrusterController) {
        m_thrusterController->update(0.05);  // 50ms delta time
        
        // Update navigation map with position tracking
        // Integrate velocity to get position
        double vx = m_thrusterController->getVelocityX();
        double vy = m_thrusterController->getVelocityY();
        double heading = m_thrusterController->getHeading();
        
        // Convert velocity to world coordinates based on heading
        double headingRad = heading * M_PI / 180.0;
        double worldVx = vx * cos(headingRad) - vy * sin(headingRad);
        double worldVy = vx * sin(headingRad) + vy * cos(headingRad);
        
        // Integrate position (0.05s delta time)
        m_navigationX += worldVx * 0.05;
        m_navigationY += worldVy * 0.05;
        
        // Update navigation map
        if (m_navigationMap) {
            m_navigationMap->updatePosition(m_navigationX, m_navigationY, heading);
        }
        
        // Apply camera movement based on thrusters
        m_cameraWidget->setOffsetX(m_thrusterController->getCameraOffsetX());
        m_cameraWidget->setOffsetY(m_thrusterController->getCameraOffsetY());
        m_cameraWidget->setRotation(m_thrusterController->getCameraRotation());
        m_cameraWidget->setMovementDirection(
            m_thrusterController->getForwardThrust(),
            m_thrusterController->getLateralThrust()
        );
        
        // Apply reticle offset
        m_reticleOverlay->setPositionOffset(
            -m_thrusterController->getCameraOffsetX() * 0.5,
            -m_thrusterController->getCameraOffsetY() * 0.5
        );
        m_reticleOverlay->setHeadingOffset(m_thrusterController->getCameraRotation());
    }
    
    if (!m_sensorSimulator) return;
    
    m_sensorSimulator->update();
    
    // Override with thruster data if active
    double vx = m_thrusterController ? m_thrusterController->getVelocityX() : 0;
    double vy = m_thrusterController ? m_thrusterController->getVelocityY() : 0;
    double vz = m_thrusterController ? m_thrusterController->getVelocityZ() : 0;
    
    // Update DVL widget with thruster velocities
    m_dvlWidget->setVelocityX(vx);
    m_dvlWidget->setVelocityY(vy);
    m_dvlWidget->setVelocityZ(vz);
    
    auto dvlData = m_sensorSimulator->getDVLData();
    m_dvlWidget->setAltitude(dvlData.altitude);
    m_dvlWidget->setStatus(dvlData.status);
    
    // Update Pressure widget
    auto pressureData = m_sensorSimulator->getPressureData();
    m_pressureWidget->setPressure(pressureData.pressure);
    m_pressureWidget->setDepth(pressureData.depth);
    m_pressureWidget->setTemperature(pressureData.temperature);
    m_pressureWidget->setStatus(pressureData.status);
    
    // Update Reticle overlay and Compass
    auto navData = m_sensorSimulator->getNavigationData();
    // Use ThrusterController's actual heading based on input controls
    double heading = m_thrusterController ? m_thrusterController->getHeading() : navData.heading;
    
    m_reticleOverlay->setAltitude(dvlData.altitude);
    m_reticleOverlay->setHeading(heading);
    m_reticleOverlay->setPitch(navData.pitch + (m_thrusterController ? m_thrusterController->getForwardThrust() * 5 : 0));
    m_reticleOverlay->setRoll(navData.roll + (m_thrusterController ? m_thrusterController->getLateralThrust() * 5 : 0));
    m_reticleOverlay->setDepth(pressureData.depth);
    m_reticleOverlay->update();
    
    // Update Compass widget with heading
    if (m_compassWidget) {
        m_compassWidget->setHeading(heading);
    }
    
    // Update camera
    m_cameraWidget->update();
}

void MainWindow::onSensorSelected(int index) {
    // Handle sensor selection
    switch (index) {
    case 0: // All Sensors
        m_dvlWidget->setVisible(true);
        m_pressureWidget->setVisible(true);
        m_cameraWidget->setVisible(true);
        m_reticleOverlay->setVisible(true);
        break;
    case 1: // DVL Sensor
        m_dvlWidget->setVisible(true);
        m_pressureWidget->setVisible(false);
        break;
    case 2: // Pressure Sensor
        m_dvlWidget->setVisible(false);
        m_pressureWidget->setVisible(true);
        break;
    case 3: // Camera Feed
        m_dvlWidget->setVisible(false);
        m_pressureWidget->setVisible(false);
        break;
    case 4: // Navigation
        m_dvlWidget->setVisible(true);
        m_pressureWidget->setVisible(false);
        break;
    }
}
