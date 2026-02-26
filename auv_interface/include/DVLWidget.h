#pragma once

#include <QWidget>
#include <QLabel>

class DVLWidget : public QWidget {
    Q_OBJECT

public:
    explicit DVLWidget(QWidget *parent = nullptr);

    void setVelocityX(double vx);
    void setVelocityY(double vy);
    void setVelocityZ(double vz);
    void setAltitude(double altitude);
    void setStatus(const QString &status);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void updateDisplay();

    QLabel *m_vxLabel;
    QLabel *m_vyLabel;
    QLabel *m_vzLabel;
    QLabel *m_altitudeLabel;
    QLabel *m_statusLabel;
    QLabel *m_titleLabel;

    double m_vx = 0.0;
    double m_vy = 0.0;
    double m_vz = 0.0;
    double m_altitude = 0.0;
    QString m_status = "OK";
};
