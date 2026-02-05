#include "desmos_qgraphics_view.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <cmath>
#include <QTimer>
#include "mini_window_desmos.h"
//gotovo

GraphView::GraphView(QWidget* parent)
    : QGraphicsView(parent)
{
    _redrawTimer = new QTimer(this);
    _redrawTimer->setSingleShot(true);

    connect(_redrawTimer, &QTimer::timeout,
            this, &GraphView::viewChanged);
}

void GraphView::drawBackground(QPainter* painter, const QRectF& rect)
{

    setStyleSheet(R"(
    GraphView {
        background-color: #1e1e1e;
        border: 2px solid #444;
        border-radius: 4px;
    }
    )");

    painter->save();

    //bitno za zoom
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    // minor = spacing za one jedva vidljive linije , major je za deblje
    const double minor = 25;
    const double major = 50;

    QPen minorPen(QColor(60, 60, 60));
    QPen majorPen(QColor(90, 90, 90));
    QPen axisPen(QColor(200, 200, 200), 2);

    // Vertikalno se dodaje linije minor i major
    for (double x = std::floor(rect.left() / minor) * minor;
         x < rect.right(); x += minor)
    {
        if (std::fmod(std::abs(x), major) < 0.001) {
            painter->setPen(majorPen);
        } else {
            painter->setPen(minorPen);
        }
        painter->drawLine(QLineF(x, rect.top(), x, rect.bottom()));
    }

    // Horizontalno se dodaje linije minor i major
    for (double y = std::floor(rect.top() / minor) * minor;
         y < rect.bottom(); y += minor)
    {
        if (std::fmod(std::abs(y), major) < 0.001) {
            painter->setPen(majorPen);
        } else {
            painter->setPen(minorPen);
        }
        painter->drawLine(QLineF(rect.left(), y, rect.right(), y));
    }

    // Dodaje aksise jasno vidljive
    painter->setPen(axisPen);
    painter->drawLine(QLineF(0, rect.top(), 0, rect.bottom()));
    painter->drawLine(QLineF(rect.left(), 0, rect.right(), 0));

    // zavrsili smo sa painterom
    painter->restore();
    // dodajemo font koji je na odabran za projekat
    QFont font = painter->font();
    // setujemo ga kako nam odgovara
    font.setPointSize(8);
    // vratimo state na veci font
    painter->setFont(font);
    //izbor boje za slova
    painter->setPen(Qt::lightGray);

    const double step = 50; // na koliko ce dodati broj

    for (double x = std::floor(rect.left() / step) * step;
         x < rect.right(); x += step)
    {
        if (x != 0)
            painter->drawText(QPointF(x + 2, 12), QString::number(x / step));
    }

    for (double y = std::floor(rect.top() / step) * step;
         y < rect.bottom(); y += step)
    {
        if (y != 0)
            painter->drawText(QPointF(2, y - 2), QString::number(-y / step));
    }

}

void GraphView::wheelEvent(QWheelEvent* event)
{

    if (event->angleDelta().y() > 0)
        scale(_zoomFactor, _zoomFactor);
    else
        scale(1.0 / _zoomFactor, 1.0 / _zoomFactor);

    _redrawTimer->start(50);

    event->accept();
}



void GraphView::mouseReleaseEvent(QMouseEvent* event)
{
    QGraphicsView::mouseReleaseEvent(event);

    if (event->button() == Qt::LeftButton)
        emit viewChanged();
}
