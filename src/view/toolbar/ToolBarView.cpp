#include "ToolBarView.hpp"
#include <QToolButton>
#include <QVBoxLayout>
#include <QButtonGroup>
#include <QColorDialog>
#include <QFileDialog>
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
      _colorButton(nullptr), _thicknessSlider(nullptr), _colorDialog(nullptr),
      _imageButton(nullptr), _eraserButton(nullptr) // _lineButton(nullptr),
{
    this->setFixedWidth(70);
    this->setStyleSheet(
        "Toolbar { "
        "   background-color: #121212; "
        "   border-right: 1px solid #282828; "
        "}"
        "QLabel { "
        "   color: #555555; "
        "   font-size: 9px; "
        "   font-weight: bold; "
        "   letter-spacing: 1px; "
        "}"
        "QToolButton { "
        "   background-color: #1e1e1e; "
        "   color: #e0e0e0; "
        "   border: none; "
        "   border-radius: 40px; "
        "   padding: 10px; "
        "   font-size: 10px; "
        "   font-weight: bold; "
        "}"
        "QToolButton:hover { "
        "   background-color: #2a2a2a; "
        "}"
        "QToolButton:checked { "
        "   background-color: #3d5afe; "
        "   color: white; "
        "}"
        "QSpinBox { "
        "   background-color: #1e1e1e; "
        "   color: white; "
        "   border: 1px solid #282828; "
        "   border-radius: 4px; "
        "   padding: 2px; "
        "}"
        "QSlider::groove:vertical { "
        "   background: #282828; width: 4px; border-radius: 2px; height:90px; "
        "}"
        "QSlider::handle:vertical { "
        "   background: #3d5afe; height: 16px; width: 16px; "
        "   margin: 0 -6px; border-radius:8px; border: 1px solid #ffffff;"
        "}"
        "QSlider::handle:vertical:hover { background: #5c78ff; }"
        );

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

    layout->addWidget(new QLabel("SIZE", this));

    _thicknessSlider = new QSlider(Qt::Vertical, this);
    _thicknessSlider->setRange(1, 50);
    _thicknessSlider->setMinimumHeight(150);
    _thicknessSlider->setCursor(Qt::PointingHandCursor);

    layout->addWidget(_thicknessSlider, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(_strokeButton, &QToolButton::clicked, this, &Toolbar::selectStroke);
    //connect(_rectButton, &QToolButton::clicked, this, &Toolbar::selectRectangle);
    connect(_colorButton, &QToolButton::clicked, this, &Toolbar::chooseColor);
    connect(_thicknessSlider, &QSlider::valueChanged, this, &Toolbar::updateThickness);
    connect(_imageButton, &QToolButton::clicked, this, &Toolbar::selectImage);
    connect(_eraserButton, &QToolButton::clicked, this, &Toolbar::selectEraser);
    //connect(_lineButton, &QToolButton::clicked, this, &Toolbar::selectLine);

    _strokeButton->setChecked(true);
    selectStroke();
    _thicknessSlider->setValue(2);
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
    QString filePath = QFileDialog::getOpenFileName(this, "Select Image", "", "Image Files (*.png *.jpg *.jpeg *.bmp *.svg)");
    if (filePath.isEmpty()) {
        _strokeButton->setChecked(true);
        selectStroke(); // vraca ga na stroke ako nema slike
        return;
    }

    auto imageTool = new ImageTool();
    imageTool->setImagePath(filePath);
    imageTool->resetImagePlaced();
    auto manager = ToolManager::instance();
    manager->activeTool(imageTool);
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
