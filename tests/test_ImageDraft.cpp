#include "RectangleDraft.hpp"
#include "RectangleItem.hpp"
#include "ImageDraft.hpp"
#include "DrawableElement.hpp"
#include <QApplication>

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>




TEST_CASE("ImageDraft - testovi", "[ImageDraft]") {


    SECTION("Konstruktor sa nepostojecim fajlom ne puca") {
        ImageDraft draft("nepostojeci.png", QPointF(0,0));
        REQUIRE(draft.data().filePath == "nepostojeci.png");
        REQUIRE(draft.data().rect.width() == Catch::Approx(1.0));
        REQUIRE(draft.data().rect.height() == Catch::Approx(1.0));
    }

    SECTION("Konstruktor sa pravim fajlom postavlja aspect ratio") {

        QPixmap pixmap(200, 100);
        pixmap.save("dummy.png");

        ImageDraft draft("dummy.png", QPointF(0,0));
        REQUIRE(draft.data().rect.width() == Catch::Approx(1.0));
        REQUIRE(draft.data().rect.height() == Catch::Approx(1.0));
        REQUIRE(draft.data().filePath == "dummy.png");
    }


    SECTION("update normalizuje pravougaonik i odrzava aspect ratio") {
        ImageDraft draft("dummy.png", QPointF(0,0));
        QRectF rect(0,0,100,50);
        draft.updateRect(rect);

        QRectF r = draft.data().rect;
        REQUIRE(r.width() == Catch::Approx(100));
        REQUIRE(r.height() == Catch::Approx(50));
    }

    SECTION("update sa obrnutim koordinatama") {
        ImageDraft draft("dummy.png", QPointF(100,50));
        draft.update(QPointF(0,0));
        QRectF r = draft.data().rect;
        REQUIRE(r.topLeft().x() <= r.bottomRight().x());
        REQUIRE(r.topLeft().y() <= r.bottomRight().y());
    }

    SECTION("update sa istim koordinatama") {
        ImageDraft draft("dummy.png", QPointF(10,10));
        draft.update(QPointF(10,10));
        QRectF r = draft.data().rect;
        REQUIRE(r.width() == Catch::Approx(0.0));
        REQUIRE(r.height() == Catch::Approx(0.0));
    }


    SECTION("toElement vraca DrawableElement sa istim podacima") {
        ImageDraft draft("dummy.png", QPointF(0,0));
        DrawableElement elem = draft.toElement();
        const ImageData& data = std::get<ImageData>(elem.data);
        REQUIRE(data.filePath == draft.data().filePath);
        REQUIRE(data.rect == draft.data().rect);
    }



    QPixmap pixmap(100, 50);
    pixmap.save("dummy_image.png");

    SECTION("move pomera pravougaonik za pozitivni delta") {
        ImageDraft draft("dummy_image.png", QPointF(10, 20));
        QRectF pre = draft.data().rect;

        draft.move(QPointF(5, 5));
        QRectF ocekivano = pre.translated(QPointF(5, 5));

        REQUIRE(draft.data().rect.topLeft() == ocekivano.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(ocekivano.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(ocekivano.height()));
    }

    SECTION("move sa nulom ne menja pravougaonik") {
        ImageDraft draft("dummy_image.png", QPointF(0, 0));
        QRectF pre = draft.data().rect;

        draft.move(QPointF(0, 0));
        REQUIRE(draft.data().rect.topLeft() == pre.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(pre.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(pre.height()));
    }

    SECTION("move sa negativnim delta pomera pravougaonik ispravno") {
        ImageDraft draft("dummy_image.png", QPointF(10, 10));
        QRectF pre = draft.data().rect;

        draft.move(QPointF(-3, -7));
        QRectF ocekivano = pre.translated(QPointF(-3, -7));

        REQUIRE(draft.data().rect.topLeft() == ocekivano.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(ocekivano.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(ocekivano.height()));
    }

    SECTION("resize primenjuje QTransform skalu ispravno") {
        ImageDraft draft("dummy_image.png", QPointF(0, 0));
        QRectF pre = draft.data().rect;

        QTransform t;
        t.scale(2.0, 3.0);

        draft.resize(t, draft.data());
        QRectF ocekivano = t.mapRect(pre);

        REQUIRE(draft.data().rect.topLeft() == ocekivano.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(ocekivano.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(ocekivano.height()));
    }

    SECTION("resize sa identitet transformom ne menja pravougaonik") {
        ImageDraft draft("dummy_image.png", QPointF(5, 5));
        QRectF pre = draft.data().rect;

        QTransform t;
        draft.resize(t, draft.data());

        REQUIRE(draft.data().rect.topLeft() == pre.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(pre.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(pre.height()));
    }

    SECTION("resize ignoriše varijante koje nisu ImageData") {
        ImageDraft draft("dummy_image.png", QPointF(1, 1));
        QRectF pre = draft.data().rect;


        RectangleData dummyRect;
        dummyRect.rect = QRectF(0,0,10,10);
        DrawableData other = dummyRect;

        QTransform t;
        t.scale(5, 5);

        draft.resize(t, other);

        REQUIRE(draft.data().rect.topLeft() == pre.topLeft());
        REQUIRE(draft.data().rect.size().width() == Catch::Approx(pre.width()));
        REQUIRE(draft.data().rect.size().height() == Catch::Approx(pre.height()));
    }




}
