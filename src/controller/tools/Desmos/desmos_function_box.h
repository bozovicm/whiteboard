#ifndef DESMOS_FUNCTION_BOX_H
#define DESMOS_FUNCTION_BOX_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QColor>
#include "cvor.h"
class desmos_function_box : public QWidget
{
    Q_OBJECT

public:
    explicit desmos_function_box(QWidget* parent = nullptr);
    QColor color() const { return _color; }
    QString text() const { return _lineEdit->text(); }
    Cvor * StartniCvorFormule;
    QColor _color;


signals:
    void colorChanged(const QColor& color);
    void requestRedraw();

private slots:
    void onPickColor();
    void onFormulaEdited();

private:
    QLineEdit* _lineEdit;
    QPushButton* _colorButton;
};

#endif // DESMOS_FUNCTION_BOX_H
