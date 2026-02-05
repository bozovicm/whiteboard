#include "Export.hpp"
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QFile>
#include <QDir>

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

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
