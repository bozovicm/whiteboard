#include "mini_window_desmos.h"
#include <QVBoxLayout>
#include <QGraphicsLineItem>
#include <cmath>
#include <QDebug>
#include "desmos_qgraphics_view.h"
// gotovo

DesmosWindow::DesmosWindow(QWidget* parent, QString tekst_prozora )
    : MiniWindow(parent, tekst_prozora,600,500)
{
    // Layout inside mini window
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(2);

    //pravimo kutujicu za unos
    _input = new QLineEdit(this);
    _input->setPlaceholderText("Enter function: sin(x), x*x, etc.");
    layout->addWidget(_input);

    // Graph view
    _scene = new QGraphicsScene(this);
    _scene->setSceneRect(-10000, -10000, 20000, 20000);
    _view = new GraphView(this);
    _view->setScene(_scene);
    _view->setFixedHeight(400);
    _view->setDragMode(QGraphicsView::ScrollHandDrag);
    _view->setRenderHint(QPainter::Antialiasing);
    _view->centerOn(0, 0);


    layout->addWidget(_view);

    connect(_input, &QLineEdit::returnPressed,
            this, &DesmosWindow::onFormulaEntered);
}

// Slot se poziva kad se pritisne enter za sad
void DesmosWindow::onFormulaEntered()
{
    constexpr double SCALE_X = 50; // mozda cu da izbacim 2 scala i zamenim za 1
    constexpr double SCALE_Y = 50;
        _scene->clear();

        QPainterPath path;
        bool first = true;

        // kvadrat koji je vidljiv
        QRectF viewRect = _view->mapToScene(
                                   _view->viewport()->rect()
                                   ).boundingRect();

        double xStart = viewRect.left()  / SCALE_X;
        double xEnd   = viewRect.right() / SCALE_X;

        double step = (xEnd - xStart)/10000; // pravi 10 000 tacaka za sad

        for (double x = xStart; x <= xEnd; x += step)
        {
            // ovde treba da se ubaci custom funkcija za sad je samo sin(x)
            double y = std::sin(x);

            QPointF p(
                x * SCALE_X,
                -y * SCALE_Y   // ⚠ invert Y
                );

            if (first) {
                path.moveTo(p);
                first = false;
            } else {
                path.lineTo(p);
            }
        }

        auto* curve = new QGraphicsPathItem(path);
        curve->setPen(QPen(Qt::blue, 2));
        curve->setZValue(10);

        _scene->addItem(curve);


}
