//#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "Export.hpp"
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QFile>
#include <QDir>

static QString tempFilePath(const QString& name) {
    return QDir::temp().filePath(name);
}

TEST_CASE("Export - PDF funkcionalnost", "[Export]") {

    SECTION("exportToPdf kreira PDF fajl") {

        QGraphicsScene scene;
        scene.addRect(0, 0, 100, 50);

        QString pdfFile = tempFilePath("test_export.pdf");

        QFile::remove(pdfFile);

        REQUIRE_FALSE(QFile::exists(pdfFile));


        REQUIRE_NOTHROW(Export::exportToPdf(&scene, pdfFile));


        REQUIRE(QFile::exists(pdfFile));

        QFile::remove(pdfFile);
    }

    SECTION("exportPdf instance metode radi bez bacanja izuzetaka") {
        QGraphicsScene scene;
        scene.addRect(0, 0, 50, 50);

        QString pdfFile = tempFilePath("test_instance.pdf");
        QFile::remove(pdfFile);

        Export exporter;

        REQUIRE_NOTHROW(exporter.exportPdf(&scene));

    }

    SECTION("exportPdf sa null scenom ne puca") {
        Export exporter;
        QGraphicsScene* scene = nullptr;

        REQUIRE_NOTHROW(exporter.exportPdf(scene));
    }

    SECTION("exportToPdf sa null scenom ne puca") {
        QGraphicsScene* scene = nullptr;
        QString pdfFile = tempFilePath("null_scene.pdf");
        REQUIRE_NOTHROW(Export::exportToPdf(scene, pdfFile));
    }
};
