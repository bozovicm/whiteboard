#ifndef DESMOS_QGRAPHICS_VIEW_H
#define DESMOS_QGRAPHICS_VIEW_H
#include "QGraphicsView"
//gotovo
class GraphView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit GraphView(QWidget* parent = nullptr);
protected:
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void wheelEvent(QWheelEvent* event) override;
    double _zoomFactor = 1.03;
    void mouseReleaseEvent(QMouseEvent* event) override;
private:
    QTimer* _redrawTimer;

signals:
    void viewChanged();
};


#endif // DESMOS_QGRAPHICS_VIEW_H
