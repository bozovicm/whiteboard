#include "mini_window_desmos.h"
#include <QVBoxLayout>
#include <QGraphicsLineItem>
#include <cmath>
#include <QDebug>
#include "desmos_qgraphics_view.h"
#include "desmos_function_box.h"
#include "parser.h"
// gotovo

DesmosWindow::DesmosWindow(QWidget* parent, QString tekst_prozora )
    : MiniWindow(parent, tekst_prozora,700,600)
{

    // Layout inside mini window
    QHBoxLayout* horizontalniBox = new QHBoxLayout(this);
    horizontalniBox->setContentsMargins(5, 45, 5, 5);
    horizontalniBox->setSpacing(5);

    // Left: function input + list container
    QVBoxLayout* leviBox = new QVBoxLayout();
    leviBox->setAlignment(Qt::AlignTop);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* addButton = new QPushButton("+",this);
    QPushButton* removeButton = new QPushButton("-",this);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(removeButton);
    //buttonLayout->addStretch(); // push buttons to left
    addButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    removeButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);


    leviBox->addLayout(buttonLayout);

    QWidget* functionContainer = new QWidget(this);


    QVBoxLayout* functionLayout = new QVBoxLayout(functionContainer);
    functionLayout->setAlignment(Qt::AlignTop);  // stack boxes from top
    functionLayout->setSpacing(0);
    functionLayout->setContentsMargins(0, 0, 0, 0);
    leviBox->addWidget(functionContainer);
    //desmos_function_box * box = new desmos_function_box();
    //leviBox->insertWidget(0,box);

    // Right: graph view
    _scene = new QGraphicsScene(this);
    _scene->setSceneRect(-10000, -10000, 20000, 20000);
    _view = new GraphView(this);
    _view->setScene(_scene);
    _view->setRenderHint(QPainter::Antialiasing);
    _view->setDragMode(QGraphicsView::ScrollHandDrag);

    QVBoxLayout* desniBox = new QVBoxLayout();
    desniBox->addWidget(_view);


    horizontalniBox->addLayout(leviBox);
    horizontalniBox->addLayout(desniBox);
    // Add left/right widgets to main layout


    // Optional: make left panel smaller
    horizontalniBox->setStretch(0, 1); // left takes 1 part
    horizontalniBox->setStretch(1, 3); // right takes 3 parts

    setLayout(horizontalniBox);

    connect(addButton, &QPushButton::clicked, [=]() mutable {
        if(this->Vektor_function_boxeva.size() < 5){
        desmos_function_box* box = new desmos_function_box(functionContainer);
        box->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed); // stretch width, fixed height
        functionLayout->addWidget(box);
        this->Vektor_function_boxeva.append(box);
        connect(box, &desmos_function_box::requestRedraw,
                this, &DesmosWindow::redrawFunctions);
        }
    });

    connect(removeButton, &QPushButton::clicked, [=]() mutable {
    if (!Vektor_function_boxeva.isEmpty()) {
        desmos_function_box* box = this->Vektor_function_boxeva.takeLast();
        functionLayout->removeWidget(box);
        box->deleteLater();
        redrawFunctions();
    }
    });

    connect(_view, &GraphView::viewChanged,
            this, &DesmosWindow::redrawFunctions);


}

// Slot se poziva kad se pritisne enter za sad
void DesmosWindow::redrawFunctions()
{
    constexpr double SCALE_X = 50; // mozda cu da izbacim 2 scala i zamenim za 1
    constexpr double SCALE_Y = 50;
    QRectF viewRect = _view->mapToScene(_view->viewport()->rect()).boundingRect();
    double xStart = viewRect.left()  / SCALE_X;
    double xEnd   = viewRect.right() / SCALE_X;
    double dif = (xEnd -xStart )/ 2;
    xStart -= dif;
    xEnd +=dif;
    _scene->clear();
    double step = (xEnd - xStart)/1000;
    QTransform t = _view->transform();
    double scaleX = t.m11(); // horizontalno skaliranje
    double scaleY = t.m22(); // vertikalno skaliranje
    for(auto boxic_mali_slatki :  Vektor_function_boxeva)
    {
        QPainterPath path;
        bool first = true;
        Cvor * cvoric = boxic_mali_slatki->StartniCvorFormule;
        if(cvoric->neTerminal != NonTerminal::PARSE_ERROR){
        for (double x = xStart; x <= xEnd; x += step)
        {
            parser::x = x;
            double y = parser::izracunajFunkciju(cvoric);
            if((!std::isnan(y) && !std::isinf(y)))
            {
                QPointF p(
                    x * SCALE_X,
                    -y * SCALE_Y
                    );

                if (first) {
                    path.moveTo(p);
                    first = false;
                } else {
                    path.lineTo(p);
                }
            }
        }
        auto* curve = new QGraphicsPathItem(path);
        curve->setPen(QPen(boxic_mali_slatki->_color, 0.5+1.5*1/scaleX));
        curve->setZValue(10);
        _scene->addItem(curve);
        }
    }
}
