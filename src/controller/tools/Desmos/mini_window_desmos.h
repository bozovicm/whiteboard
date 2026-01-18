#ifndef DESMOS_WINDOW_H
#define DESMOS_WINDOW_H

#include "mini_window.h"
#include <QLineEdit>
#include <QGraphicsView>
#include <QGraphicsScene>
// gotovo
class DesmosWindow : public MiniWindow
{
    Q_OBJECT

public:
    explicit DesmosWindow(QWidget* parent = nullptr,const QString tekst_prozora = "");

private slots:
    void onFormulaEntered(); // kad se pritisne enter se pozove

private:
    QLineEdit* _input;          // input onaj formula
    QGraphicsView* _view;       // qgraphicsview
    QGraphicsScene* _scene;     // scena glavna
};

#endif // DESMOS_WINDOW_H
