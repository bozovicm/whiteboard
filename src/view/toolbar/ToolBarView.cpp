#include "ToolBarView.hpp"
#include <QToolButton>
#include <QVBoxLayout>
#include <QButtonGroup>
#include <QColorDialog>
#include <QSpinBox>
#include <QLabel>
#include "ToolManager.hpp"
#include "StrokeTool.hpp"
#include "RectangleTool.hpp"
#include "ImageTool.hpp"
#include "EraserTool.hpp"
//#include "LineTool.hpp"

Toolbar::Toolbar(QWidget* parent)
    : QWidget(parent), _strokeButton(nullptr),/* _rectButton(nullptr),*/
      _colorButton(nullptr), _thicknessSpinBox(nullptr), _colorDialog(nullptr),
      _imageButton(nullptr), _eraserButton(nullptr) // _lineButton(nullptr),
      {
    auto layout = new QVBoxLayout(this);

    _strokeButton = new QToolButton(this);
    _strokeButton->setText("Stroke");
    _strokeButton->setCheckable(true);
    
    //_rectButton = new QToolButton(this);
    //_rectButton->setText("Rectangle");
    //_rectButton->setCheckable(true);
    
    _imageButton = new QToolButton(this);
    _imageButton->setText("Image");
    _imageButton->setCheckable(true);

    _eraserButton = new QToolButton(this);
    _eraserButton->setText("Eraser");
    _eraserButton->setCheckable(true);

    auto group = new QButtonGroup(this);  //aktivan je samo jedan tool, automatske menja stanje ako kliknes na drugi
    group->setExclusive(true);
    group->addButton(_strokeButton);
    //group->addButton(_rectButton);
    group->addButton(_imageButton);
    group->addButton(_eraserButton);

    layout->addWidget(_strokeButton);
    //layout->addWidget(_rectButton);
    layout->addWidget(_imageButton);
    layout->addWidget(_eraserButton);

    layout->addSpacing(12);

    layout->addWidget(new QLabel(tr("Color:"), this));
    _colorButton = new QToolButton(this);
    _colorButton->setMinimumHeight(30);
    _colorDialog = new QColorDialog(this);
    _colorDialog->setOption(QColorDialog::NoButtons);
    updateColorButtonStyle();
    layout->addWidget(_colorButton);

    layout->addWidget(new QLabel(tr("Thickness:"), this));
    _thicknessSpinBox = new QSpinBox(this);
    _thicknessSpinBox->setMinimum(1);
    _thicknessSpinBox->setMaximum(20);
    _thicknessSpinBox->setValue(2);
    layout->addWidget(_thicknessSpinBox);

    layout->addStretch();

    connect(_strokeButton, &QToolButton::clicked, this, &Toolbar::selectStroke);
    //connect(_rectButton, &QToolButton::clicked, this, &Toolbar::selectRectangle);
    connect(_colorButton, &QToolButton::clicked, this, &Toolbar::chooseColor);
    connect(_thicknessSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &Toolbar::updateThickness);
    connect(_imageButton, &QToolButton::clicked, this, &Toolbar::selectImage);
    connect(_eraserButton, &QToolButton::clicked, this, &Toolbar::selectEraser);
    //connect(_lineButton, &QToolButton::clicked, this, &Toolbar::selectLine);
    
    _strokeButton->setChecked(true);
    selectStroke();
}

Toolbar::~Toolbar() {
}

void Toolbar::selectStroke() {
    auto manager = ToolManager::instance();
    manager->activeTool(new StrokeTool());
}

/*void Toolbar::selectRectangle() {
    auto manager = ToolManager::instance();
    manager->activeTool(new RectangleTool());
}*/

void Toolbar::selectImage() {
    auto manager = ToolManager::instance();
    manager->activeTool(new ImageTool());
}

void Toolbar::selectEraser() {
    auto manager = ToolManager::instance();
    manager->activeTool(new EraserTool());
}

void Toolbar::chooseColor() {
    _colorDialog->exec();
    auto manager = ToolManager::instance();
    manager->lineColor(_colorDialog->currentColor());
    updateColorButtonStyle();
}

void Toolbar::updateThickness(int value) {
    auto manager = ToolManager::instance();
    manager->lineThickness(static_cast<qreal>(value));
}

void Toolbar::updateColorButtonStyle() {
    auto manager = ToolManager::instance();
    QColor color = manager->lineColor();
    QString style = QString("background-color: rgb(%1, %2, %3);")
                        .arg(color.red()).arg(color.green()).arg(color.blue());
    _colorButton->setStyleSheet(style);
}
