#pragma once

#include <QWidget>
#include <QList>
#include <QLabel>

class QToolButton;
class QColorDialog;
class QSpinBox;
class QSlider;

class Toolbar : public QWidget {
    Q_OBJECT
public:
    explicit Toolbar(QWidget* parent = nullptr);
    ~Toolbar() override;
    int polygonSides() const;

signals:
    void requestColorChange(QColor& color);
    void requestThicknessChange(qreal thickness);

private slots:
    void selectStroke();
    void selectRectangle();
    void chooseColor();
    void updateThickness(int value);
    void selectImage();
    void selectCircle(); 
    void selectEraser();
    void selectSelect();
    void editElementColor();
    void editElementThickness();
    void selectLine();
    void selectMarker();
    void updatePalette(bool isMarker);  
    void selectPolygon();
    void selectDesmos();

private:
    QToolButton* _strokeButton;
    QToolButton* _rectButton;
    QToolButton* _colorButton;
    QSlider* _thicknessSlider;
    QColorDialog* _colorDialog;
    QToolButton* _imageButton;
    QToolButton* _circleButton;
    QToolButton* _eraserButton;
    QToolButton* _selectButton;
    QToolButton* _elColorButton;
    QToolButton* _elThicknessButton;
    QToolButton* _lineButton;
    QToolButton* _markerButton;        
    QList<QToolButton*> _colorButtons;
    QToolButton* _polygonButton;
    QSpinBox* _polygonSidesSpinBox;
    QLabel* _sidesLabel;
    QToolButton* _desmosButton;


    qreal saveStrokeThickness;
    // qreal thicknessMin = 0.1;
    // qreal thicknessMax = 1.0;
    qreal thicknessMin = 1.;
    qreal thicknessMax = 10.;

    void updateColorButtonStyle();
    static QToolButton* createButton(
        QWidget* parent,
        const QString& iconPath,
        const QString& tooltip);
};
