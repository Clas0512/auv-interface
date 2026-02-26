#include "SettingsPage.h"
#include "KeyboardLogsWidget.h"
#include "ThrusterController.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QScrollArea>

SettingsPage::SettingsPage(ThrusterController *thrusterController, QWidget *parent)
    : QWidget(parent)
    , m_keyboardLogsWidget(nullptr)
    , m_maxVelocitySpinBox(nullptr)
    , m_accelerationSpinBox(nullptr)
    , m_thrusterController(thrusterController)
{
    setupUI();
    setupStyle();
}

void SettingsPage::setupUI() {
    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // Left panel - Velocity Settings
    auto *settingsPanel = new QWidget(this);
    auto *settingsLayout = new QVBoxLayout(settingsPanel);
    settingsLayout->setContentsMargins(0, 0, 0, 0);
    settingsLayout->setSpacing(15);

    // Title
    auto *titleLabel = new QLabel("Velocity Settings", this);
    titleLabel->setStyleSheet(R"(
        color: #00ffff;
        font-size: 16px;
        font-weight: bold;
    )");
    settingsLayout->addWidget(titleLabel);

    // Max Velocity Group
    auto *maxVelGroup = new QGroupBox("Maximum Velocity (m/s)", this);
    maxVelGroup->setStyleSheet(R"(
        QGroupBox {
            color: #00ffff;
            border: 1px solid #00ffff;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 3px 0 3px;
        }
    )");
    auto *maxVelLayout = new QVBoxLayout(maxVelGroup);

    auto *maxVelDescLabel = new QLabel("Set the maximum velocity for the submarine", this);
    maxVelDescLabel->setStyleSheet("color: #88ccff; font-size: 11px;");
    maxVelLayout->addWidget(maxVelDescLabel);

    m_maxVelocitySpinBox = new QDoubleSpinBox(this);
    m_maxVelocitySpinBox->setMinimum(0.1);
    m_maxVelocitySpinBox->setMaximum(20.0);  // Increased range
    // Load current value from ThrusterController
    m_maxVelocitySpinBox->setValue(m_thrusterController ? m_thrusterController->getMaxVelocity() : 5.0);
    m_maxVelocitySpinBox->setSingleStep(0.5);
    m_maxVelocitySpinBox->setDecimals(1);
    m_maxVelocitySpinBox->setStyleSheet(R"(
        QDoubleSpinBox {
            background-color: rgba(0, 20, 40, 200);
            color: #00ff00;
            border: 1px solid #00ffff;
            border-radius: 3px;
            padding: 5px;
            font-size: 12px;
        }
        QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {
            background-color: rgba(0, 40, 80, 200);
            border: none;
            width: 20px;
        }
        QDoubleSpinBox::up-button:hover, QDoubleSpinBox::down-button:hover {
            background-color: rgba(0, 80, 120, 200);
        }
    )");
    maxVelLayout->addWidget(m_maxVelocitySpinBox);
    settingsLayout->addWidget(maxVelGroup);

    // Acceleration Group
    auto *accelGroup = new QGroupBox("Acceleration (m/s²)", this);
    accelGroup->setStyleSheet(R"(
        QGroupBox {
            color: #00ffff;
            border: 1px solid #00ffff;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 3px 0 3px;
        }
    )");
    auto *accelLayout = new QVBoxLayout(accelGroup);

    auto *accelDescLabel = new QLabel("Set the acceleration rate for the submarine", this);
    accelDescLabel->setStyleSheet("color: #88ccff; font-size: 11px;");
    accelLayout->addWidget(accelDescLabel);

    m_accelerationSpinBox = new QDoubleSpinBox(this);
    m_accelerationSpinBox->setMinimum(0.1);
    m_accelerationSpinBox->setMaximum(10.0);  // Increased range
    // Load current value from ThrusterController
    m_accelerationSpinBox->setValue(m_thrusterController ? m_thrusterController->getAcceleration() : 2.0);
    m_accelerationSpinBox->setSingleStep(0.5);
    m_accelerationSpinBox->setDecimals(1);
    m_accelerationSpinBox->setStyleSheet(R"(
        QDoubleSpinBox {
            background-color: rgba(0, 20, 40, 200);
            color: #00ff00;
            border: 1px solid #00ffff;
            border-radius: 3px;
            padding: 5px;
            font-size: 12px;
        }
        QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {
            background-color: rgba(0, 40, 80, 200);
            border: none;
            width: 20px;
        }
        QDoubleSpinBox::up-button:hover, QDoubleSpinBox::down-button:hover {
            background-color: rgba(0, 80, 120, 200);
        }
    )");
    accelLayout->addWidget(m_accelerationSpinBox);
    settingsLayout->addWidget(accelGroup);

    settingsLayout->addStretch();

    // Connect signals
    connect(m_maxVelocitySpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SettingsPage::onMaxVelocityChanged);
    connect(m_accelerationSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SettingsPage::onAccelerationChanged);

    mainLayout->addWidget(settingsPanel, 1);

    // Right panel - Keyboard Logs
    m_keyboardLogsWidget = new KeyboardLogsWidget(this);
    mainLayout->addWidget(m_keyboardLogsWidget, 1);
}

void SettingsPage::setupStyle() {
    setStyleSheet(R"(
        QWidget {
            background-color: #000000;
        }
    )");
}

void SettingsPage::onMaxVelocityChanged(double value) {
    if (m_thrusterController) {
        m_thrusterController->setMaxVelocity(value);
    }
}

void SettingsPage::onAccelerationChanged(double value) {
    if (m_thrusterController) {
        m_thrusterController->setAcceleration(value);
    }
}
