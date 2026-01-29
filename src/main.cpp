#include "mainwindow.h"
#include "BackendManager.hpp"
#include "LocalBackend.hpp"
#include "ToolManager.hpp"
#include "StrokeTool.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<PageSize>("PageSize");
    qRegisterMetaType<PageTheme>("PageTheme");

    BackendManager::instance()->changeBackend(new LocalBackend());
    ToolManager::instance()->activeTool(new StrokeTool());

    MainWindow w;
    w.show();
    return a.exec();
}
