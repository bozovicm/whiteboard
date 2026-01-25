#pragma once

#include <QWidget>
#include <QList>

class QToolButton;
class QColorDialog;
class QSpinBox;
class QSlider;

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
    void selectImage();
    void selectEraser();
    void selectMarker();
    void updatePalette(bool isMarker);   
    //void selectLine();

private:
    QToolButton* _strokeButton;
    QToolButton* _rectButton;
    QToolButton* _colorButton;
    QSlider* _thicknessSlider;
    QColorDialog* _colorDialog;
    QToolButton* _imageButton;
    QToolButton* _eraserButton;
    QToolButton* _markerButton;        
    QList<QToolButton*> _colorButtons; 


    void updateColorButtonStyle();
};
