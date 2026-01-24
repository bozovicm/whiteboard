#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _view = new View(this);
    setCentralWidget(_view);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete _view;
}
