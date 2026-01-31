#include "catch.hpp"
#include "ImageItem.hpp"
#include <QApplication>
#include <QPainter>

// static int argc_dummy2 = 1;
// static char app_name2[] = "tests";
// static char* argv_dummy2[] = { app_name2, nullptr };
// static QApplication app2(argc_dummy2, argv_dummy2);

TEST_CASE("ImageItem - profesionalni testovi", "[ImageItem]") {

    SECTION("Konstruktor + getData") {
        ImageData data;
        data.filePath = "dummy.png";
        data.rect = QRectF(0,0,50,50);

        ImageItem item(data);
        DrawableData retrieved = item.getData();
        const ImageData& r = std::get<ImageData>(retrieved);
        REQUIRE(r.filePath == data.filePath);
        REQUIRE(r.rect == data.rect);
    }

    SECTION("boundingRect vraca ispravan rect") {
        ImageData data;
        data.rect = QRectF(5,5,30,20);
        ImageItem item(data);
        QRectF bRect = item.boundingRect();
        REQUIRE(bRect == data.rect);
    }

    SECTION("sync menja podatke") {
        ImageData original;
        original.rect = QRectF(0,0,10,10);
        ImageItem item(original);

        ImageData updated;
        updated.rect = QRectF(5,5,20,15);
        item.sync(updated);

        DrawableData data = item.getData();
        const ImageData& result = std::get<ImageData>(data);

        REQUIRE(result.rect == updated.rect);
    }

    SECTION("sync sa pogresnim tipom DrawableData ne menja podatke") {
        ImageData original;
        original.rect = QRectF(0,0,10,10);
        ImageItem item(original);

        RectangleData wrong;
        item.sync(wrong);

        DrawableData data = item.getData();
        const ImageData& result = std::get<ImageData>(data);

        REQUIRE(result.rect == original.rect);
    }

    SECTION("paint sa null pixmap ne puca") {
        ImageData data;
        data.filePath = "";
        data.rect = QRectF(0,0,10,10);

        ImageItem item(data);
        QPixmap buffer(50,50);
        QPainter painter(&buffer);
        QStyleOptionGraphicsItem option;
        option.state = QStyle::State_None;

        REQUIRE_NOTHROW(item.paint(&painter, &option, nullptr));
    }
};
