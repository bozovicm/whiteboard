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
#include <QTimer>
#include "UiManager.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"
#include "Desmos/mini_window_desmos.h"
#include "Export.hpp"

QWidget* MainWindow::central = nullptr;
DesmosWindow * MainWindow::centralni_desmos = nullptr;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
#ifdef Q_OS_WIN
    QTimer::singleShot(0, this, QWidget::showMaximized);
#else
    showMaximized();
#endif
    setWindowIcon(QIcon(":/whiteboard.png"));
    setWindowTitle("whiteboard");
    MainWindow::central = new QWidget(this);
    setCentralWidget(central);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);

    statusBar()->hide();

    _view = new View(central);
    _view->initialize();
    _view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addWidget(_view);

    _export = new Export(this);

    QToolBar* topBar = new QToolBar(this);
    topBar->setMovable(false);
    topBar->setFloatable(false);


    QWidget* spacer = new QWidget(this);
    spacer->setFixedWidth(100);
    // topBar->addWidget(spacer);

    _toolbar = new Toolbar(this);
    _toolbarBar = new QToolBar(tr("Tools"), this);
    _toolbarBar->setOrientation(Qt::Vertical);
    _toolbarBar->setAllowedAreas(Qt::LeftToolBarArea | Qt::RightToolBarArea);
    _toolbarBar->setMovable(false);
    _toolbarBar->setFloatable(false);
    _toolbarBar->setMinimumWidth(100);
    _toolbarBar->addWidget(_toolbar);

    addToolBar(Qt::LeftToolBarArea, _toolbarBar);
    topBar->raise();
    addToolBar(Qt::TopToolBarArea, topBar);

    createToolbarToggleButton(topBar);
    topBar->addSeparator();
    createPageControlButtons(topBar);
    topBar->addSeparator();
    createUndoRedoButtons(topBar);
    topBar->addSeparator();
    createPageSizeSelection(topBar);
    topBar->addSeparator();
    createPageThemeSelection(topBar);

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

void MainWindow::createToolbarToggleButton(QToolBar* tBar) {
    QAction* toggleAction = tBar->addAction(tr("Hide Tools"));

    connect(toggleAction, &QAction::triggered, this, [this, toggleAction]() {
        bool visible = !_toolbarBar->isVisible();
        _toolbarBar->setVisible(visible);
        toggleAction->setText(visible ? tr("Hide Tools") : tr("Show Tools"));
    });

    // QPushButton* toggleBtn = new QPushButton(tr("Hide Tools"), this);
    // toggleBtn->setMaximumWidth(100);
    
    // connect(toggleBtn, &QPushButton::clicked, [this, toggleBtn]() {
    //     bool visible = !_toolbarBar->isVisible();
    //     _toolbarBar->setVisible(visible);
    //     toggleBtn->setText(visible ? tr("Hide Tools") : tr("Show Tools"));
    // });
}

void MainWindow::createPageControlButtons(QToolBar* tBar) {
    if (!tBar) return;
    QStyle* style = QApplication::style();

    QIcon prevIcon = style->standardIcon(QStyle::SP_ArrowLeft);
    QIcon nextIcon = style->standardIcon(QStyle::SP_ArrowRight);
    QIcon addIcon  = style->standardIcon(QStyle::SP_FileDialogNewFolder);
    QIcon delIcon  = style->standardIcon(QStyle::SP_TrashIcon);
    QIcon expIcon  = style->standardIcon(QStyle::SP_DialogSaveButton);

    QPushButton* prevPage = new QPushButton(prevIcon, "", this);
    prevPage->setToolTip("Previous page");
    connect(prevPage, &QPushButton::clicked, [this, prevPage]() {
       _view->previousPage();
    });

    QPushButton* nextPage = new QPushButton(nextIcon, "", this);
    nextPage->setToolTip("Next page");
    connect(nextPage, &QPushButton::clicked, [this, nextPage]() {
        _view->nextPage();
    });

    QPushButton* removePage = new QPushButton(delIcon, "", this);
    removePage->setToolTip("Remove current page");
    connect(removePage, &QPushButton::clicked, _view, &View::receiveRemovePageRequest);

    QPushButton* addPage = new QPushButton(addIcon, "", this);
    addPage->setToolTip("Add page");
    connect(addPage, &QPushButton::clicked, _view, &View::receiveAddPageRequest);

    QPushButton* exportPage = new QPushButton(expIcon, "", this);
    exportPage->setToolTip(tr("Export Current Page to PDF"));
    connect(exportPage, &QPushButton::clicked, [this]() {
        if (_export && _view && _view->currentPageScene()) {
            _export->exportPdf(_view->currentPageScene());
        }
    });

    for (QPushButton* b : { prevPage, nextPage, addPage, removePage, exportPage }) {
        b->setFlat(true);
        b->setFocusPolicy(Qt::NoFocus);
        b->setIconSize(QSize(16, 16));
        b->setFixedSize(26, 26);
        tBar->addWidget(b);
    }
}

void MainWindow::createUndoRedoButtons(QToolBar* tBar) {
    QPushButton* undo = new QPushButton(this);
    undo->setIcon(QIcon(":/icons/undo.svg"));
    undo->setFlat(true);
    undo->setToolTip("Undo");
    connect(undo, &QPushButton::clicked, _view, &View::receiveUndoRequest);
    tBar->addWidget(undo);

    QPushButton* redo = new QPushButton(this);
    redo->setFlat(true);
    redo->setToolTip("Redo");
    redo->setIcon(QIcon(":/icons/redo.svg"));
    connect(redo, &QPushButton::clicked, _view, &View::receiveRedoRequest);
    tBar->addWidget(redo);
}

void MainWindow::createPageSizeSelection(QToolBar* tBar) {
    _sizesList = new QComboBox(this);
    auto* um = UiManager::instance();
    for (const PageSize& size: um->pageSizes())
        _sizesList->addItem(size.name, QVariant::fromValue(size));

    connect(_sizesList, &QComboBox::activated, this, [this, um](int idx) {
        auto size = _sizesList->itemData(idx).value<PageSize>();
        um->defaultSize = size;
        _view->editPageSize(size);
    });

    tBar->addWidget(_sizesList);
}

void MainWindow::createPageThemeSelection(QToolBar* tBar) {
    _themesList = new QComboBox(this);
    auto* um = UiManager::instance();
    for (const PageTheme& theme: um->pageThemes())
        _themesList->addItem(theme.name, QVariant::fromValue(theme));

    connect(_themesList, &QComboBox::activated, this, [this, um](int idx) {
        auto theme = _themesList->itemData(idx).value<PageTheme>();
        um->defaultTheme = theme;
        _view->editPageTheme(theme);
    });

    tBar->addWidget(_themesList);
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
