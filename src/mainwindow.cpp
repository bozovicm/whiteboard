#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QToolButton>
#include <QFileDialog>
#include <QFontDialog>
#include <QColorDialog>
#include "ToolManager.hpp"
#include "ImageTool.hpp"
#include "TextTool.hpp"
#include <QInputDialog>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    _view = new View(this);
    setCentralWidget(_view);

    // Dugme za slike
    QToolButton* importImageButton = new QToolButton(this);
    importImageButton->setText("Import Image");
    importImageButton->move(10, 10);
    importImageButton->show();

    connect(importImageButton, &QToolButton::clicked, this, [=]() {
        QString imagePath = QFileDialog::getOpenFileName(this, "Select Image", "", "Images (*.png *.jpg *.jpeg *.bmp *.svg)");
        if (imagePath.isEmpty()) return;

        if (!_imageTool) _imageTool = new ImageTool();
        _imageTool->setImagePath(imagePath);
        _imageTool->resetImagePlaced();
        ToolManager::instance()->activeTool(_imageTool);
        _view->setCursor(Qt::CrossCursor);
    });

    // Dugme za tekst
    QToolButton* textButton = new QToolButton(this);
    textButton->setText("Text");
    textButton->move(10, 50);
    textButton->show();

    connect(textButton, &QToolButton::clicked, this, [=]() {

        if (!_textTool)
            _textTool = new TextTool();

        bool ok;
        QFont font = QFontDialog::getFont(&ok, this);
        if (!ok) return;

        QColor color = QColorDialog::getColor(Qt::white, this);
        if (!color.isValid()) return;

        _textTool->setFont(font);
        _textTool->setColor(color);

        ToolManager::instance()->activeTool(_textTool); // SETTER, ne getter
        _view->setCursor(Qt::IBeamCursor);

        // macOS workaround: odloži fokus za sledeći event loop
        QTimer::singleShot(0, _view, [this](){ _view->setFocus(Qt::FocusReason::OtherFocusReason); });
    });



}

MainWindow::~MainWindow() {
    delete ui;
}
