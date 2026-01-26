#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "Controller.hpp"
#include "AddPageRequestModel.hpp"
#include "view/toolbar/ToolBarView.hpp"
#include "EditTool.hpp"
#include <QToolBar>
#include <QDebug>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _view = new View(this);
    setCentralWidget(_view);


    _toolbar = new Toolbar(this);
    _toolbarBar = new QToolBar(tr("Tools"), this);
    _toolbarBar->setOrientation(Qt::Vertical);
    _toolbarBar->setAllowedAreas(Qt::LeftToolBarArea | Qt::RightToolBarArea);
    _toolbarBar->setMovable(false);
    _toolbarBar->setFloatable(false);
    _toolbarBar->setMinimumWidth(100);
    _toolbarBar->addWidget(_toolbar);

    addToolBar(Qt::LeftToolBarArea, _toolbarBar);
    
    createToolbarToggleButton();

    connect(_toolbar, &Toolbar::requestColorChange, this, &MainWindow::changeElementColor);
    connect(_toolbar, &Toolbar::requestThicknessChange, this, &MainWindow::changeElementThickness);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete _view;
}

void MainWindow::createToolbarToggleButton() {
    QPushButton* toggleBtn = new QPushButton(tr("Show Tools"), this);
    toggleBtn->setMaximumWidth(100);
    
    connect(toggleBtn, &QPushButton::clicked, [this, toggleBtn]() {
        bool visible = !_toolbarBar->isVisible();
        _toolbarBar->setVisible(visible);
        toggleBtn->setText(visible ? tr("Hide Tools") : tr("Show Tools"));
    });

    statusBar()->addPermanentWidget(toggleBtn);
}


void MainWindow::changeElementColor(QColor color) {
    PageScene* scene = _view->currentPageScene();
    if (!scene) return;


    EditTool editTool;
    editTool.setColor(color);
    editTool.changeColor(scene);
}

void MainWindow::changeElementThickness(qreal thickness) {
    PageScene* scene = _view->currentPageScene();
    if (!scene) return;

    EditTool editTool;
    editTool.setWidth(thickness);
    editTool.changeWidth(scene);
}
