#include "DVLWidget.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPainter>
#include <QPaintEvent>

DVLWidget::DVLWidget(QWidget *parent)
    : QWidget(parent)
    , m_vxLabel(nullptr)
    , m_vyLabel(nullptr)
    , m_vzLabel(nullptr)
    , m_altitudeLabel(nullptr)
    , m_statusLabel(nullptr)
    , m_titleLabel(nullptr)
{
    setMinimumHeight(150);
    setMaximumHeight(180);
    setStyleSheet("background: transparent; border: none;");
    setupUI();
}

void DVLWidget::setupUI() {
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    
    // Title
    m_titleLabel = new QLabel("DVL SENSOR", this);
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
    
    // Velocity X
    auto *vxTitle = new QLabel("Velocity X:", this);
    vxTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(vxTitle, 0, 0);
    m_vxLabel = new QLabel("0.00 m/s", this);
    m_vxLabel->setStyleSheet("color: #ffffff; border: none; background: transparent; font-family: monospace;");
    gridLayout->addWidget(m_vxLabel, 0, 1);
    
    // Velocity Y
    auto *vyTitle = new QLabel("Velocity Y:", this);
    vyTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(vyTitle, 1, 0);
    m_vyLabel = new QLabel("0.00 m/s", this);
    m_vyLabel->setStyleSheet("color: #ffffff; border: none; background: transparent; font-family: monospace;");
    gridLayout->addWidget(m_vyLabel, 1, 1);
    
    // Velocity Z
    auto *vzTitle = new QLabel("Velocity Z:", this);
    vzTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(vzTitle, 2, 0);
    m_vzLabel = new QLabel("0.00 m/s", this);
    m_vzLabel->setStyleSheet("color: #ffffff; border: none; background: transparent; font-family: monospace;");
    gridLayout->addWidget(m_vzLabel, 2, 1);
    
    // Altitude
    auto *altTitle = new QLabel("Altitude:", this);
    altTitle->setStyleSheet("color: #88ccff; border: none; background: transparent;");
    gridLayout->addWidget(altTitle, 3, 0);
    m_altitudeLabel = new QLabel("0.00 m", this);
    m_altitudeLabel->setStyleSheet("color: #00ff88; border: none; background: transparent; font-family: monospace; font-weight: bold;");
    gridLayout->addWidget(m_altitudeLabel, 3, 1);
    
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

void DVLWidget::setVelocityX(double vx) {
    m_vx = vx;
    updateDisplay();
}

void DVLWidget::setVelocityY(double vy) {
    m_vy = vy;
    updateDisplay();
}

void DVLWidget::setVelocityZ(double vz) {
    m_vz = vz;
    updateDisplay();
}

void DVLWidget::setAltitude(double altitude) {
    m_altitude = altitude;
    updateDisplay();
}

void DVLWidget::setStatus(const QString &status) {
    m_status = status;
    updateDisplay();
}

void DVLWidget::updateDisplay() {
    m_vxLabel->setText(QString::number(m_vx, 'f', 2) + " m/s");
    m_vyLabel->setText(QString::number(m_vy, 'f', 2) + " m/s");
    m_vzLabel->setText(QString::number(m_vz, 'f', 2) + " m/s");
    m_altitudeLabel->setText(QString::number(m_altitude, 'f', 2) + " m");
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

void DVLWidget::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
}
