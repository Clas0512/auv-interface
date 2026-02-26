#pragma once

#include <QWidget>
#include <QLabel>
#include <QVector>
#include <QPointF>

class ThrusterController;

struct MapPosition {
    double x;
    double y;
    double heading;
};

class NavigationMapWidget : public QWidget {
    Q_OBJECT

public:
    explicit NavigationMapWidget(ThrusterController *thrusterController, QWidget *parent = nullptr);

    void updatePosition(double x, double y, double heading);
    void clearTrail();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUI();
    void drawMap(QPainter &painter);
    void drawGrid(QPainter &painter);
    void drawTrail(QPainter &painter);
    void drawSubmarine(QPainter &painter);
    void drawLegend(QPainter &painter);

    QLabel *m_titleLabel;
    ThrusterController *m_thrusterController;
    
    // Map data
    QVector<MapPosition> m_trail;
    double m_currentX = 0.0;
    double m_currentY = 0.0;
    double m_currentHeading = 0.0;
    
    // Display parameters
    double m_scale = 1.0;  // pixels per meter
    double m_mapWidth = 0.0;
    double m_mapHeight = 0.0;
    int m_centerX = 0;
    int m_centerY = 0;
    
    static constexpr int MAX_TRAIL_POINTS = 1000;
    static constexpr double INITIAL_SCALE = 2.0;  // 2 pixels per meter
};
