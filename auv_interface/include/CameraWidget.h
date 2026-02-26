#pragma once

#include <QWidget>
#include <QImage>
#include <QTimer>

class CameraWidget : public QWidget {
    Q_OBJECT

public:
    explicit CameraWidget(QWidget *parent = nullptr);
    ~CameraWidget();

    void startCamera();
    void stopCamera();

    // Camera offset for thruster feedback
    void setOffsetX(double offset) { m_offsetX = offset; }
    void setOffsetY(double offset) { m_offsetY = offset; }
    void setRotation(double rotation) { m_rotation = rotation; }

    // Movement direction for visual feedback
    void setMovementDirection(double forward, double lateral);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateFrame();

private:
    void generateDummyFrame();

    QImage m_currentFrame;
    QTimer *m_frameTimer;
    int m_frameCounter;
    
    // Camera offset for thruster feedback
    double m_offsetX = 0.0;
    double m_offsetY = 0.0;
    double m_rotation = 0.0;
    
    // Movement direction
    double m_movementForward = 0.0;
    double m_movementLateral = 0.0;
    
    // Simulated underwater scene parameters
    float m_bubblePositions[10][2];
    float m_fishPositions[5][3];  // x, y, phase
};
