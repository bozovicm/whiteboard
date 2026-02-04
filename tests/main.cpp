#define CATCH_CONFIG_RUNNER
#include <catch2/catch_session.hpp>
#include "BackendManager.hpp"
#include "LocalBackend.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    BackendManager::instance()->changeBackend(new LocalBackend());
    return Catch::Session().run(argc, argv);
}
