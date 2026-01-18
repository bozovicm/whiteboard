#pragma once

#include <QWidget>

class QToolButton;
class QColorDialog;
class QSpinBox;

class Toolbar : public QWidget {
    Q_OBJECT
public:
    explicit Toolbar(QWidget* parent = nullptr);
    ~Toolbar() override;

private slots:
    void selectStroke();
    void selectRectangle();
    void chooseColor();
    void updateThickness(int value);

private:
    QToolButton* _strokeButton;
    QToolButton* _rectButton;
    QToolButton* _colorButton;
    QSpinBox* _thicknessSpinBox;
    QColorDialog* _colorDialog;

    void updateColorButtonStyle();
};
