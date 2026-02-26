#pragma once

#include <QWidget>
#include <QLabel>

class PressureWidget : public QWidget {
    Q_OBJECT

public:
    explicit PressureWidget(QWidget *parent = nullptr);

    void setPressure(double pressure);
    void setDepth(double depth);
    void setTemperature(double temperature);
    void setStatus(const QString &status);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void updateDisplay();

    QLabel *m_pressureLabel;
    QLabel *m_depthLabel;
    QLabel *m_temperatureLabel;
    QLabel *m_statusLabel;
    QLabel *m_titleLabel;

    double m_pressure = 101325.0;  // Pa (1 atm at surface)
    double m_depth = 0.0;          // meters
    double m_temperature = 15.0;   // Celsius
    QString m_status = "OK";
};
