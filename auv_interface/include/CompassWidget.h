#pragma once

#include <QWidget>
#include <QLabel>

class CompassWidget : public QWidget {
    Q_OBJECT

public:
    explicit CompassWidget(QWidget *parent = nullptr);

    void setHeading(double heading);  // in degrees (0-360)
    double getHeading() const { return m_heading; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUI();
    void drawCompass(QPainter &painter);

    QLabel *m_titleLabel;
    double m_heading = 0.0;  // in degrees
    
    // Compass drawing parameters
    int m_centerX = 0;
    int m_centerY = 0;
    int m_radius = 0;
};
