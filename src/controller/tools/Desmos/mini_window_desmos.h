#ifndef DESMOS_WINDOW_H
#define DESMOS_WINDOW_H

#include "mini_window.h"
#include <QLineEdit>
#include <QGraphicsView>
#include <QGraphicsScene>
#include "desmos_function_box.h"
#include "desmos_qgraphics_view.h"
// gotovo
class DesmosWindow : public MiniWindow
{
    Q_OBJECT

public:
    explicit DesmosWindow(QWidget* parent = nullptr,const QString tekst_prozora = "");
    void redrawFunctions();

private:
    QLineEdit* _input;          // input onaj formula
    GraphView* _view;       // qgraphicsview
    QGraphicsScene* _scene;     // scena glavna
    QVector<desmos_function_box*> Vektor_function_boxeva;

};

#endif // DESMOS_WINDOW_H
