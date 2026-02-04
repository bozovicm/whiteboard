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
#include <QComboBox>
#include "UiManager.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"
#include "Desmos/mini_window_desmos.h"

QWidget* MainWindow::central = nullptr;
DesmosWindow * MainWindow::centralni_desmos = nullptr;



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // Create a container (central widget)
    MainWindow::central = new QWidget(this);
    setCentralWidget(central);

    // Create your view as a child of the central widget
    _view = new View(MainWindow::central);

    // Make a layout to manage _view
    auto* layout = new QVBoxLayout(MainWindow::central);
    layout->setContentsMargins(0, 0, 0, 0); // no margins
    layout->addWidget(_view);               // _view fills the layout

    // Optional: make _view expand as much as possible
    _view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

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
    createPageSizeSelection();
    createPageThemeSelection();

    connect(_toolbar, &Toolbar::requestColorChange, this, &MainWindow::changeElementColor);
    connect(_toolbar, &Toolbar::requestThicknessChange, this, &MainWindow::changeElementThickness);
    connect(_view, &View::sendUpdateThemesSelect, this, &MainWindow::setTheme);
    connect(_view, &View::sendUpdateSizesSelect, this, &MainWindow::setSize);

    setTheme(UiManager::instance()->defaultTheme);
    setSize(UiManager::instance()->defaultSize);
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

void MainWindow::createPageSizeSelection() {
    _sizesList = new QComboBox(this);
    auto* um = UiManager::instance();
    for (const PageSize& size: um->pageSizes())
        _sizesList->addItem(size.name, QVariant::fromValue(size));

    connect(_sizesList, &QComboBox::activated, this, [this](int idx) {
        auto size = _sizesList->itemData(idx).value<PageSize>();
        _view->editPageSize(size);
    });

    statusBar()->addWidget(_sizesList);
}

void MainWindow::createPageThemeSelection() {
    _themesList = new QComboBox(this);
    auto* um = UiManager::instance();
    for (const PageTheme& theme: um->pageThemes())
        _themesList->addItem(theme.name, QVariant::fromValue(theme));

    connect(_themesList, &QComboBox::activated, this, [this](int idx) {
        auto theme = _themesList->itemData(idx).value<PageTheme>();
        _view->editPageTheme(theme);
    });

    statusBar()->addWidget(_themesList);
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

void MainWindow::setTheme(const PageTheme& theme) {
    for (int i = 0; i < _themesList->count(); ++i) {
        auto itemTheme = _themesList->itemData(i).value<PageTheme>();
        if (itemTheme == theme) {
            QSignalBlocker blocker(_themesList);
            _themesList->setCurrentIndex(i);
            return;
        }
    }
}

void MainWindow::setSize(const PageSize& size) {
    for (int i = 0; i < _sizesList->count(); ++i) {
        auto itemSize = _sizesList->itemData(i).value<PageSize>();
        if (itemSize == size) {
            QSignalBlocker blocker(_sizesList);
            _sizesList->setCurrentIndex(i);
            return;
        }
    }
}
