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

signals:
    void requestColorChange(QColor& color);
    void requestThicknessChange(qreal thickness);

private slots:
    void selectStroke();
    void selectRectangle();
    void chooseColor();
    void updateThickness(int value);
    void selectImage();
    void selectEraser();
<<<<<<< HEAD
    void selectMove();
    void selectSelect();
    void selectResize();
    void editElementColor();
    void editElementThickness();
    void selectLine();
=======
    void selectMarker();
    void updatePalette(bool isMarker);   
    //void selectLine();
>>>>>>> toolbar

private:
    QToolButton* _strokeButton;
    QToolButton* _rectButton;
    QToolButton* _colorButton;
    QSlider* _thicknessSlider;
    QColorDialog* _colorDialog;
    QToolButton* _imageButton;
    QToolButton* _eraserButton;
<<<<<<< HEAD
    QToolButton* _moveButton;
    QToolButton* _resizeButton;
    QToolButton* _selectButton;
    QToolButton* _elColorButton;
    QToolButton* _elThicknessButton;


    QToolButton* _lineButton;
=======
    QToolButton* _markerButton;        
    QList<QToolButton*> _colorButtons; 

>>>>>>> toolbar

    void updateColorButtonStyle();
};
