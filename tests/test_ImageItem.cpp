#include "ImageDraft.hpp"
#include "ImageItem.hpp"
#include <QApplication>
#include <QPainter>

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>


// static int argc_dummy2 = 1;
// static char app_name2[] = "tests";
// static char* argv_dummy2[] = { app_name2, nullptr };
// static QApplication app2(argc_dummy2, argv_dummy2);

static void createDummyImage(const QString& path, int w = 100, int h = 50) {
    QPixmap pixmap(w, h);
    pixmap.fill(Qt::white);
    pixmap.save(path);
}

TEST_CASE("ImageItem – testovi", "[ImageItem]") {


    SECTION("Konstruktor ispravno cuva ImageData i getData ga vraca") {
        ImageData data;
        data.filePath = "dummy.png";
        data.rect = QRectF(0, 0, 50, 40);

        ImageItem item(data);
        DrawableData returned = item.getData();

        const ImageData& r = std::get<ImageData>(returned);
        REQUIRE(r.filePath == data.filePath);
        REQUIRE(r.rect == data.rect);
    }

    SECTION("boundingRect vraca tacno isti pravougaonik kao u ImageData") {
        ImageData data;
        data.rect = QRectF(10, 20, 30, 40);

        ImageItem item(data);
        REQUIRE(item.boundingRect() == data.rect);
    }


    SECTION("sync sa ImageData menja interne podatke") {
        ImageData initial;
        initial.rect = QRectF(0, 0, 10, 10);

        ImageItem item(initial);

        ImageData updated;
        updated.rect = QRectF(5, 5, 20, 15);

        item.sync(updated);

        const ImageData& result =
            std::get<ImageData>(item.getData());

        REQUIRE(result.rect == updated.rect);
    }


    SECTION("sync sa pogresnim tipom DrawableData ne menja stanje") {
        ImageData initial;
        initial.rect = QRectF(0, 0, 10, 10);

        ImageItem item(initial);

        RectangleData wrong;
        wrong.rect = QRectF(100, 100, 50, 50);

        item.sync(wrong);

        const ImageData& result =
            std::get<ImageData>(item.getData());

        REQUIRE(result.rect == initial.rect);
    }


    SECTION("getDraft vraca validan ImageDraft sa istim podacima") {
        ImageData data;
        data.filePath = "dummy.png";
        data.rect = QRectF(0, 0, 30, 30);

        ImageItem item(data);

        DrawableDraft* draft = item.getDraft();
        REQUIRE(draft != nullptr);

        auto* imageDraft = dynamic_cast<ImageDraft*>(draft);
        REQUIRE(imageDraft != nullptr);
        REQUIRE(imageDraft->data().rect == data.rect);

        delete draft;
    }


    SECTION("paint ne puca ako pixmap ne postoji") {
        ImageData data;
        data.filePath = "";
        data.rect = QRectF(0, 0, 20, 20);

        ImageItem item(data);

        QPixmap buffer(100, 100);
        QPainter painter(&buffer);

        QStyleOptionGraphicsItem option;
        option.state = QStyle::State_None;

        REQUIRE_NOTHROW(item.paint(&painter, &option, nullptr));
    }


    SECTION("paint sa validnom slikom prolazi bez greske") {
        createDummyImage("image_item_dummy.png");

        ImageData data;
        data.filePath = "image_item_dummy.png";
        data.rect = QRectF(0, 0, 50, 25);

        ImageItem item(data);

        QPixmap buffer(100, 100);
        QPainter painter(&buffer);

        QStyleOptionGraphicsItem option;
        option.state = QStyle::State_None;

        REQUIRE_NOTHROW(item.paint(&painter, &option, nullptr));
    }


    SECTION("paint iscrtava selekcioni okvir kada je item selektovan") {
        createDummyImage("image_item_selected.png");

        ImageData data;
        data.filePath = "image_item_selected.png";
        data.rect = QRectF(0, 0, 40, 40);

        ImageItem item(data);

        QPixmap buffer(100, 100);
        QPainter painter(&buffer);

        QStyleOptionGraphicsItem option;
        option.state = QStyle::State_Selected;

        REQUIRE_NOTHROW(item.paint(&painter, &option, nullptr));
    }
    }
