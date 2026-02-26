#include "PressureWidget.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QPaintEvent>

PressureWidget::PressureWidget(QWidget *parent)
    : QWidget(parent)
    , m_pressureLabel(nullptr)
    , m_depthLabel(nullptr)
    , m_temperatureLabel(nullptr)
    , m_statusLabel(nullptr)
    , m_titleLabel(nullptr)
{
    setMinimumHeight(150);
    setMaximumHeight(180);
    setStyleSheet("background: transparent; border: none;");
    setupUI();
}

void PressureWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    
    // Title
    m_titleLabel = new QLabel("PRESSURE SENSOR", this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet("color: #00ffff; border: none; background: transparent;");
    mainLayout->addWidget(m_titleLabel);
    
    // Data grid
    auto *gridLayout = new QGridLayout();
    gridLayout->setSpacing(8);
    
    // Pressure
    auto *pressureTitle = new QLabel("Pressure:", this);
    pressureTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(pressureTitle, 0, 0);
    m_pressureLabel = new QLabel("101325 Pa", this);
    m_pressureLabel->setStyleSheet("color: #ffffff; border: none; background: transparent; font-family: monospace;");
    gridLayout->addWidget(m_pressureLabel, 0, 1);
    
    // Depth
    auto *depthTitle = new QLabel("Depth:", this);
    depthTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(depthTitle, 1, 0);
    m_depthLabel = new QLabel("0.00 m", this);
    m_depthLabel->setStyleSheet("color: #00ff88; border: none; background: transparent; font-family: monospace; font-weight: bold;");
    gridLayout->addWidget(m_depthLabel, 1, 1);
    
    // Temperature
    auto *tempTitle = new QLabel("Temperature:", this);
    tempTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(tempTitle, 2, 0);
    m_temperatureLabel = new QLabel("15.0 °C", this);
    m_temperatureLabel->setStyleSheet("color: #ffffff; border: none; background: transparent; font-family: monospace;");
    gridLayout->addWidget(m_temperatureLabel, 2, 1);
    
    mainLayout->addLayout(gridLayout);
    
    // Status
    auto *statusLayout = new QHBoxLayout();
    auto *statusTitle = new QLabel("Status:", this);
    statusTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    statusLayout->addWidget(statusTitle);
    
    m_statusLabel = new QLabel("OK", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    statusLayout->addWidget(m_statusLabel);
    statusLayout->addStretch();
    
    mainLayout->addLayout(statusLayout);
    mainLayout->addStretch();
}

void PressureWidget::setPressure(double pressure) {
    m_pressure = pressure;
    updateDisplay();
}

void PressureWidget::setDepth(double depth) {
    m_depth = depth;
    updateDisplay();
}

void PressureWidget::setTemperature(double temperature) {
    m_temperature = temperature;
    updateDisplay();
}

void PressureWidget::setStatus(const QString &status) {
    m_status = status;
    updateDisplay();
}

void PressureWidget::updateDisplay() {
    m_pressureLabel->setText(QString::number(m_pressure / 1000.0, 'f', 2) + " kPa");
    m_depthLabel->setText(QString::number(m_depth, 'f', 2) + " m");
    m_temperatureLabel->setText(QString::number(m_temperature, 'f', 1) + " °C");
    m_statusLabel->setText(m_status);
    
    // Update status color
    if (m_status == "OK") {
        m_statusLabel->setStyleSheet("color: #00ff00; background: transparent; padding: 2px 0px;");
    } else if (m_status == "WARNING") {
        m_statusLabel->setStyleSheet("color: #ffaa00; background: transparent; padding: 2px 0px;");
    } else {
        m_statusLabel->setStyleSheet("color: #ff0000; background: transparent; padding: 2px 0px;");
    }
}

void PressureWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
}
