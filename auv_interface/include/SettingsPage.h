#pragma once

#include <QWidget>
#include <QDoubleSpinBox>

class KeyboardLogsWidget;
class ThrusterController;

class SettingsPage : public QWidget {
    Q_OBJECT

public:
    explicit SettingsPage(ThrusterController *thrusterController, QWidget *parent = nullptr);

    KeyboardLogsWidget *getKeyboardLogsWidget() const { return m_keyboardLogsWidget; }

private slots:
    void onMaxVelocityChanged(double value);
    void onAccelerationChanged(double value);

private:
    void setupUI();
    void setupStyle();

    KeyboardLogsWidget *m_keyboardLogsWidget;
    QDoubleSpinBox *m_maxVelocitySpinBox;
    QDoubleSpinBox *m_accelerationSpinBox;
    ThrusterController *m_thrusterController;
};
