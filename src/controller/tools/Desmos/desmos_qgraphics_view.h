#ifndef DESMOS_QGRAPHICS_VIEW_H
#define DESMOS_QGRAPHICS_VIEW_H
#include "QGraphicsView"
//gotovo
class GraphView : public QGraphicsView
{
    Q_OBJECT
public:
    using QGraphicsView::QGraphicsView;

protected:
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void wheelEvent(QWheelEvent* event) override;
    double _zoomFactor = 1.03;

};


#endif // DESMOS_QGRAPHICS_VIEW_H
