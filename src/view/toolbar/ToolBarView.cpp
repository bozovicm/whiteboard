#include "ToolBarView.hpp"
#include <QToolButton>
#include <QVBoxLayout>
#include <QButtonGroup>
#include <QColorDialog>
#include <QFileDialog>
#include <QSpinBox>
#include <QLabel>
#include <QIcon>
#include <QSize>
#include <QInputDialog>
#include <QGridLayout>
#include "ToolManager.hpp"
#include "StrokeTool.hpp"
#include "RectangleTool.hpp"
#include "ImageTool.hpp"
#include "EraserTool.hpp"
#include "MarkerTool.hpp"
#include "MoveTool.hpp"
#include "EditTool.hpp"
#include "SelectTool.hpp"
#include "LineTool.hpp"
#include "CircleTool.hpp"
#include "PolygonTool.hpp"

Toolbar::Toolbar(QWidget* parent)
    : QWidget(parent), _strokeButton(nullptr), _rectButton(nullptr),
      _colorButton(nullptr), _thicknessSlider(nullptr), _colorDialog(nullptr),
      _imageButton(nullptr), _circleButton(nullptr), _eraserButton(nullptr),_markerButton(nullptr),
      _colorButtons(), _lineButton(nullptr), _polygonButton(nullptr), _polygonSidesSpinBox(nullptr), _sidesLabel(nullptr)
{   

    this->setFixedWidth(70);
    this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    this->setStyleSheet(
        "Toolbar { "
        "   background-color: #121212; "
        "   border-right: 1px solid #282828; "
        "}"
        "QLabel { "
        "   color: #555555; "
        "   font-size: 10px; "
        "   font-weight: bold; "
        "   letter-spacing: 1px; "
        "}"
        "QToolButton { "
        "   background-color: transparent; "
        "   border: none; "
        "   border-radius: 5px; "
        "   padding: 5x; "
        "}"
        "QToolButton:hover { "
        "   background-color: rgba(255, 255, 255, 0.1); "
        "}"
        "QToolButton:checked { "
        "   background-color: rgba(61, 90, 254, 0.3); "
        "   border: 1px solid #3d5afe; "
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
    layout->setAlignment(Qt::AlignCenter);

    _strokeButton = new QToolButton(this);
    _strokeButton->setIcon(QIcon(":/icons/stroke.svg"));
    _strokeButton->setIconSize(QSize(32, 32));
    _strokeButton->setToolTip("Stroke Tool");
    _strokeButton->setCheckable(true);
    
    _markerButton = new QToolButton(this);
    _markerButton->setIcon(QIcon(":/icons/marker.svg"));
    _markerButton->setIconSize(QSize(32, 32));
    _markerButton->setToolTip("Marker Tool");
    _markerButton->setCheckable(true);

    _lineButton = new QToolButton(this);
    _lineButton->setIcon(QIcon(":/icons/line.svg"));
    _lineButton->setIconSize(QSize(32, 32));
    _lineButton->setToolTip("Line Tool");
    _lineButton->setCheckable(true);

    _rectButton = new QToolButton(this);
    _rectButton->setIcon(QIcon(":/icons/rectangle.svg"));
    _rectButton->setIconSize(QSize(32, 32));
    _rectButton->setToolTip("Rectangle Tool");
    _rectButton->setCheckable(true);

    _imageButton = new QToolButton(this);
    _imageButton->setIcon(QIcon(":/icons/image.svg"));
    _imageButton->setIconSize(QSize(32, 32));
    _imageButton->setToolTip("Insert Image");
    _imageButton->setCheckable(true);

    _circleButton = new QToolButton(this);
    _circleButton->setIcon(QIcon(":/icons/circle.svg"));
    _circleButton->setIconSize(QSize(32, 32));
    _circleButton->setToolTip("Circle Tool");
    _circleButton->setCheckable(true);

    _polygonButton = new QToolButton(this);
    _polygonButton->setIcon(QIcon(":/icons/polygon.svg"));
    _polygonButton->setIconSize(QSize(32, 32));
    _polygonButton->setToolTip("Polygon Tool");
    _polygonButton->setCheckable(true);

    _eraserButton = new QToolButton(this);
    _eraserButton->setIcon(QIcon(":/icons/eraser.svg"));
    _eraserButton->setIconSize(QSize(32, 32));
    _eraserButton->setToolTip("Eraser Tool");
    _eraserButton->setCheckable(true);

    _selectButton = new QToolButton(this);
    _selectButton->setIcon(QIcon(":/icons/select.svg"));
    _selectButton->setIconSize(QSize(32, 32));
    _selectButton->setToolTip("Select Tool");
    _selectButton->setCheckable(true);

    _moveButton = new QToolButton(this);
    _moveButton->setIcon(QIcon(":/icons/move.svg"));
    _moveButton->setIconSize(QSize(32, 32));
    _moveButton->setToolTip("Move Tool");
    _moveButton->setCheckable(true);

    _resizeButton = new QToolButton(this);
    _resizeButton->setIcon(QIcon(":/icons/resize.svg"));
    _resizeButton->setIconSize(QSize(32, 32));
    _resizeButton->setToolTip("Resize Tool");
    _resizeButton->setCheckable(true);

    _elColorButton = new QToolButton(this);
    _elColorButton->setText("Color");
    _elColorButton->setCheckable(true);

    _elThicknessButton = new QToolButton(this);
    _elThicknessButton->setText("Width");
    _elThicknessButton->setCheckable(true);

    auto group = new QButtonGroup(this);  //aktivan je samo jedan tool, automatske menja stanje ako kliknes na drugi
    group->setExclusive(true);
    group->addButton(_strokeButton);

    group->addButton(_lineButton);
    group->addButton(_markerButton);
    group->addButton(_rectButton);
    group->addButton(_imageButton);
    group->addButton(_circleButton);
    group->addButton(_polygonButton);
    group->addButton(_eraserButton);
    group->addButton(_selectButton);
    group->addButton(_moveButton);
    group->addButton(_resizeButton);
    group->addButton(_elColorButton);
    group->addButton(_elThicknessButton);



    layout->addWidget(_strokeButton, 0, Qt::AlignCenter);
    layout->addWidget(_markerButton, 0, Qt::AlignCenter);
    layout->addWidget(_lineButton, 0, Qt::AlignCenter);
    layout->addWidget(_rectButton, 0, Qt::AlignCenter);
    layout->addWidget(_imageButton, 0, Qt::AlignCenter);
    layout->addWidget(_circleButton, 0, Qt::AlignCenter);
    layout->addWidget(_polygonButton, 0, Qt::AlignCenter);
    
    _sidesLabel = new QLabel("Sides", this);
    _sidesLabel->setAlignment(Qt::AlignCenter);
    _sidesLabel->hide();
    layout->addWidget(_sidesLabel, 0, Qt::AlignCenter);
    _polygonSidesSpinBox = new QSpinBox(this);
    _polygonSidesSpinBox->setRange(3, 20);
    _polygonSidesSpinBox->setValue(3);
    _polygonSidesSpinBox->hide();
    layout->addWidget(_polygonSidesSpinBox, 0, Qt::AlignCenter);


    layout->addWidget(_eraserButton, 0, Qt::AlignCenter);
    layout->addWidget(_selectButton, 0, Qt::AlignCenter);
    layout->addWidget(_moveButton, 0, Qt::AlignCenter);
    layout->addWidget(_resizeButton, 0, Qt::AlignCenter);
    layout->addWidget(_elColorButton, 0, Qt::AlignCenter);
    layout->addWidget(_elThicknessButton, 0, Qt::AlignCenter);

    layout->addSpacing(12);

    layout->addWidget(new QLabel(tr("Palette"), this), 0, Qt::AlignCenter);
    auto paletteGrid = new QGridLayout();
    paletteGrid->setSpacing(4);
    for (int i = 0; i < 6; ++i) {
        auto btn = new QToolButton(this);
        btn->setFixedSize(24, 24);
        _colorButtons.append(btn);
        paletteGrid->addWidget(btn, i / 2, i % 2);
    }
    layout->addLayout(paletteGrid);

    layout->addWidget(new QLabel(tr("Color:"), this), 0, Qt::AlignCenter);
    _colorButton = new QToolButton(this);
    _colorButton->setMinimumHeight(30);

    _colorDialog = new QColorDialog(this);
    _colorDialog->setOption(QColorDialog::DontUseNativeDialog); 

    updateColorButtonStyle();
    layout->addWidget(_colorButton, 0, Qt::AlignCenter);

    layout->addWidget(new QLabel("Size", this), 0, Qt::AlignCenter);

    _thicknessSlider = new QSlider(Qt::Vertical, this);
    _thicknessSlider->setRange(thicknessMin, thicknessMax);
    _thicknessSlider->setMinimumHeight(150);
    _thicknessSlider->setValue(ToolManager::instance()->lineThickness());
    saveStrokeThickness = ToolManager::instance()->lineThickness();
    _thicknessSlider->setCursor(Qt::PointingHandCursor);

    layout->addWidget(_thicknessSlider, 0, Qt::AlignHCenter);
    layout->addStretch();


    connect(_strokeButton, &QToolButton::clicked, this, &Toolbar::selectStroke);
    connect(_lineButton, &QToolButton::clicked, this, &Toolbar::selectLine);
    connect(_markerButton, &QToolButton::clicked, this, &Toolbar::selectMarker);
    connect(_rectButton, &QToolButton::clicked, this, &Toolbar::selectRectangle);
    connect(_colorButton, &QToolButton::clicked, this, &Toolbar::chooseColor);
    connect(_thicknessSlider, &QSlider::valueChanged, this, &Toolbar::updateThickness);
    connect(_imageButton, &QToolButton::clicked, this, &Toolbar::selectImage);
    connect(_circleButton, &QToolButton::clicked, this, &Toolbar::selectCircle);
    connect(_polygonButton, &QToolButton::clicked, this, &Toolbar::selectPolygon);
    connect(_eraserButton, &QToolButton::clicked, this, &Toolbar::selectEraser);
    connect(_moveButton, &QToolButton::clicked, this, &Toolbar::selectMove);
    connect(_resizeButton, &QToolButton::clicked, this, &Toolbar::selectResize);
    connect(_selectButton, &QToolButton::clicked, this, &Toolbar::selectSelect);
    connect(_elColorButton, &QToolButton::clicked, this, &Toolbar::editElementColor);
    connect(_elThicknessButton, &QToolButton::clicked, this, &Toolbar::editElementThickness);
    connect(_polygonSidesSpinBox, &QSpinBox::valueChanged, this, [](int value) {
        ToolManager::instance()->polygonSides(value);
    });
    _strokeButton->setChecked(true);
    selectStroke();
    _thicknessSlider->setValue(0.5);
}

Toolbar::~Toolbar() {
}

int Toolbar::polygonSides() const {
    return _polygonSidesSpinBox->value();
}

void Toolbar::selectStroke() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new StrokeTool());
    manager->lineThickness(saveStrokeThickness);
    _thicknessSlider->setValue(saveStrokeThickness);
    updatePalette(false);
}

void Toolbar::selectMarker() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();    
    auto manager = ToolManager::instance();
    manager->activeTool(new MarkerTool());

    saveStrokeThickness = manager->lineThickness();
    auto thickness = qMin(manager->lineThickness() * 2, thicknessMax);
    manager->lineThickness(thickness);
    _thicknessSlider->setValue(thickness);

    QColor yellowMarker("#f4f487");
    yellowMarker.setAlpha(120); 
    manager->lineColor(yellowMarker);
    
    updatePalette(true); 
}

void Toolbar::selectRectangle() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new RectangleTool());
    updatePalette(false);
}

void Toolbar::selectCircle() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new CircleTool());
    updatePalette(false);
}

void Toolbar::selectPolygon() {
    _sidesLabel->show(); 
    _polygonSidesSpinBox->show(); 
    auto manager = ToolManager::instance(); 
    manager->activeTool(new PolygonTool()); 
    updatePalette(false); 
}

void Toolbar::selectImage() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Image",
        "",
        "Image Files (*.png *.jpg *.jpeg *.bmp *.svg)",
        nullptr,
        QFileDialog::DontUseNativeDialog
        );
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
    updatePalette(false);
}
void Toolbar::selectEraser() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new EraserTool());
    updatePalette(false);
}

void Toolbar::selectLine() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->lineThickness(saveStrokeThickness);
    _thicknessSlider->setValue(saveStrokeThickness);
    manager->activeTool(new LineTool());
}

void Toolbar::selectMove() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new MoveTool());
}
void Toolbar::selectResize() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new EditTool());
}

void Toolbar::editElementColor() {
    _colorDialog->exec();
    QColor color = _colorDialog->currentColor();
    updateColorButtonStyle();
    emit requestColorChange(color);

}

void Toolbar::editElementThickness() {
    qreal thickness;
    bool ok = false;
    thickness = QInputDialog::getDouble(
        this,
        "Thicnkess",
        "Enter thickness (1-50):",
        10, 1, 50, 1,
        &ok
        );

    if (ok) {
        emit requestThicknessChange(thickness);
    }

}

void Toolbar::selectSelect() {
    _sidesLabel->hide();
    _polygonSidesSpinBox->hide();
    auto manager = ToolManager::instance();
    manager->activeTool(new SelectTool());
}

void Toolbar::chooseColor() {
    if (_colorDialog->exec() == QDialog::Accepted) {
        QColor selectedColor = _colorDialog->currentColor();
        
        auto manager = ToolManager::instance();
        manager->lineColor(selectedColor);
    
        updateColorButtonStyle();
        updatePalette(false); 
    }
}

void Toolbar::updateThickness(int value) {
    auto manager = ToolManager::instance();
    manager->lineThickness(static_cast<qreal>(value));
}

void Toolbar::updateColorButtonStyle() {
    auto manager = ToolManager::instance();
    QColor color = manager->lineColor();
    QString style = QString("background-color: rgba(%1, %2, %3, %4); border-radius: 4px; border: 1px solid #333;")
                        .arg(color.red()).arg(color.green()).arg(color.blue()).arg(color.alpha());
    _colorButton->setStyleSheet(style);
}
void Toolbar::updatePalette(bool isMarker) {
    const QList<QString> normalColors = {"#000000", "#FF0000", "#056705", "#0000FF", "#FFA500", "#b208b2"};
    const QList<QString> markerColors = {"#f4f487", "#76ff76", "#fa88fa", "#9cf5f5", "#f9d188", "#d1b0f2"};
    
    const auto& colors = isMarker ? markerColors : normalColors;

    auto manager = ToolManager::instance();
    QColor currentColor = manager->lineColor();

    for (int i = 0; i < _colorButtons.size(); ++i) {
        QString hex = colors[i];
        auto btn = _colorButtons[i];
        
        bool isActive = (QColor(hex).name().toUpper() == currentColor.name().toUpper());
        QString borderStyle = isActive ? "3px solid #57d4fa" : "1px solid #ffffff";

        btn->setStyleSheet(QString(
            "QToolButton {"
            "   background-color: %1;"
            "   border-radius: 12px;"
            "   border: %2;"
            "}"
            "QToolButton:hover {"
            "   border: 2px solid white;"
            "}"
        ).arg(hex, borderStyle));
        
        btn->disconnect();
        connect(btn, &QToolButton::clicked, this, [this, hex, isMarker]() {
            QColor c(hex);
            auto manager = ToolManager::instance();
        
            if (isMarker) {
                c.setAlpha(120);
            } else {
                c.setAlpha(255);
            }
            
            manager->lineColor(c);
            updateColorButtonStyle();
            
            updatePalette(isMarker); 
        });
    }
}
