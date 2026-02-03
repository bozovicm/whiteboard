#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "View.hpp"
#include "PageScene.hpp"
#include <QToolButton>    // Eraser
#include "EraserTool.hpp" // Eraser
#include "Export.hpp"// Export
#include <QToolBar>
#include "toolbar/ToolBarView.hpp"
#include <QComboBox>
#include "Desmos/mini_window_desmos.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    static QWidget* central;
    static DesmosWindow * centralni_desmos;
private slots:
    void changeElementColor(QColor color);
    void changeElementThickness(qreal thickness);

public slots:
    void setTheme(const PageTheme& theme);
    void setSize(const PageSize& size);

private:
    Ui::MainWindow *ui;
    View* _view;
    Toolbar* _toolbar = nullptr;
    QToolBar* _toolbarBar = nullptr;
    void createToolbarToggleButton();
    void createPageControlButtons();
    void createUndoRedoButtons();
    void createPageSizeSelection();
    void createPageThemeSelection();
    EraserTool* _eraserTool; //Dodato Eraser
    QToolButton* _eraseButton; //Dodato Eraser
    Export* _export; //Eksport

    QComboBox* _themesList;
    QComboBox* _sizesList;
};

#endif // MAINWINDOW_H
