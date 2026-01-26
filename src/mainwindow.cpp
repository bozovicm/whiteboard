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
    createPageControlButtons();
    createUndoRedoButtons();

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

void MainWindow::createPageControlButtons() {
    QStyle* style = QApplication::style();

    QIcon prevIcon = style->standardIcon(QStyle::SP_ArrowLeft);
    QIcon nextIcon = style->standardIcon(QStyle::SP_ArrowRight);
    QIcon addIcon  = style->standardIcon(QStyle::SP_FileDialogNewFolder);
    QIcon delIcon  = style->standardIcon(QStyle::SP_TrashIcon);

    QPushButton* prevPage = new QPushButton(prevIcon, "", this);
    connect(prevPage, &QPushButton::clicked, [this, prevPage]() {
       _view->previousPage();
    });
    statusBar()->addWidget(prevPage);

    QPushButton* nextPage = new QPushButton(nextIcon, "", this);
    connect(nextPage, &QPushButton::clicked, [this, nextPage]() {
        _view->nextPage();
    });
    statusBar()->addWidget(nextPage);

    QPushButton* removePage = new QPushButton(delIcon, "", this);
    connect(removePage, &QPushButton::clicked, _view, &View::receiveRemovePageRequest);
    statusBar()->addWidget(removePage);

    QPushButton* addPage = new QPushButton(addIcon, "", this);
    connect(addPage, &QPushButton::clicked, _view, &View::receiveAddPageRequest);
    statusBar()->addWidget(addPage);

    for (QPushButton* b : { prevPage, nextPage, addPage, removePage }) {
        b->setFlat(true);
        b->setFocusPolicy(Qt::NoFocus);
        b->setIconSize(QSize(16, 16));
        b->setFixedSize(22, 22);
    }
}

void MainWindow::createUndoRedoButtons() {
    auto* separator = new QFrame(this);
    separator->setFrameShape(QFrame::VLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setLineWidth(1);
    statusBar()->addWidget(separator);

    QPushButton* undo = new QPushButton(tr("Undo"), this);
    connect(undo, &QPushButton::clicked, _view, &View::receiveUndoRequest);
    statusBar()->addWidget(undo);

    QPushButton* redo = new QPushButton(tr("Redo"), this);
    connect(redo, &QPushButton::clicked, _view, &View::receiveRedoRequest);
    statusBar()->addWidget(redo);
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
