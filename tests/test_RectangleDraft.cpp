#include "RectangleDraft.hpp"
#include "DrawableData.hpp"
#include "DrawableElement.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>


#include <QPointF>
#include <QRectF>
#include <QColor>


void REQUIRERectsEqual(const QRectF& r1, const QRectF& r2) {
    REQUIRE(r1.x() == Catch::Approx(r2.x()));
    REQUIRE(r1.y() == Catch::Approx(r2.y()));
    REQUIRE(r1.width() == Catch::Approx(r2.width()));
    REQUIRE(r1.height() == Catch::Approx(r2.height()));
}

TEST_CASE("RectangleDraft - testovi", "[RectangleDraft]") {


    SECTION("Konstruktor sa pocetnom tackom inicijalizuje pravougaonik dimenzija 1x1") {
        const QPointF startPos(10.0, 20.0);

        RectangleDraft draft(startPos);
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == startPos);
        REQUIRE(rect.width() == Catch::Approx(1.0));
        REQUIRE(rect.height() == Catch::Approx(1.0));
    }

    SECTION("Konstruktor sa negativnim koordinatama radi") {
        RectangleDraft draft(QPointF(-5, -10));
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == QPointF(-5, -10));
        REQUIRE(rect.width() == Catch::Approx(1.0));
        REQUIRE(rect.height() == Catch::Approx(1.0));
    }

    SECTION("update menja dimenzije pravougaonika i normalizuje ga") {
        RectangleDraft draft(QPointF(10, 10));
        draft.update(QPointF(5, 5));
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == QPointF(5, 5));
        REQUIRE(rect.bottomRight() == QPointF(10, 10));
    }

    SECTION("updateRect direktno postavlja novi pravougaonik") {
        RectangleDraft draft(QPointF(0, 0));
        const QRectF newRect(3, 4, 20, 10);

        draft.updateRect(newRect);
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.x() == Catch::Approx(newRect.x()));
        REQUIRE(rect.y() == Catch::Approx(newRect.y()));
        REQUIRE(rect.width() == Catch::Approx(newRect.width()));
        REQUIRE(rect.height() == Catch::Approx(newRect.height()));
    }

    SECTION("setStyle postavlja boju ivice i debljinu linije") {
        RectangleDraft draft(QPointF(0, 0));
        const QColor color = Qt::blue;
        const qreal thickness = 4.5;

        draft.setStyle(color, thickness);
        const RectangleData& data = draft.data();

        REQUIRE(data.strokeColor == color);
        REQUIRE(data.strokeWidth == Catch::Approx(thickness));
    }

    SECTION("toElement kreira DrawableElement sa istim RectangleData") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setStyle(Qt::green, 2.0);
        draft.update(QPointF(10, 10));

        DrawableElement element = draft.toElement();
        const auto& data = std::get<RectangleData>(element.data);

        REQUIRE(data.rect.x() == Catch::Approx(draft.data().rect.x()));
        REQUIRE(data.rect.y() == Catch::Approx(draft.data().rect.y()));
        REQUIRE(data.rect.width() == Catch::Approx(draft.data().rect.width()));
        REQUIRE(data.rect.height() == Catch::Approx(draft.data().rect.height()));
        REQUIRE(data.strokeColor == draft.data().strokeColor);
        REQUIRE(data.strokeWidth == Catch::Approx(draft.data().strokeWidth));


        const RectangleData& original = draft.data();
        REQUIRE(original.rect == draft.data().rect);
    }


    SECTION("update sa istom tackom ne menja dimenzije") {
        RectangleDraft draft(QPointF(5, 5));
        draft.update(QPointF(5, 5));
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == QPointF(5, 5));
        REQUIRE(rect.width() == Catch::Approx(0.0));
        REQUIRE(rect.height() == Catch::Approx(0.0));
    }

    SECTION("setStyle sa 0 debljinom radi") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setStyle(Qt::red, 0.0);
        const RectangleData& data = draft.data();

        REQUIRE(data.strokeWidth == Catch::Approx(0.0));
        REQUIRE(data.strokeColor == Qt::red);
    }

    SECTION("updateRect sa ekstremnim dimenzijama") {
        RectangleDraft draft(QPointF(0, 0));
        QRectF hugeRect(-1000, -1000, 5000, 3000);

        draft.updateRect(hugeRect);
        const QRectF rect = draft.data().rect;

        REQUIRE(rect == hugeRect);
    }

    SECTION("toElement vraća kopiju i ne utiče na original") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setStyle(Qt::yellow, 3.0);

        auto element = draft.toElement();
        auto oldData = draft.data();

        draft.update(QPointF(10, 10));
        const auto& elemData = std::get<RectangleData>(element.data);

        REQUIRE(elemData.rect != draft.data().rect);
        REQUIRE(elemData.strokeColor == oldData.strokeColor);
        REQUIRE(elemData.strokeWidth == Catch::Approx(oldData.strokeWidth));
    }



    SECTION("move pomera pravougaonik za pozitivan pomak") {
        RectangleDraft draft(QPointF(10, 20));
        QRectF before = draft.data().rect;

        draft.move(QPointF(5, 5));
        QRectF expected = before.translated(QPointF(5, 5));

        REQUIRERectsEqual(draft.data().rect, expected);
    }

    SECTION("move sa nultim pomakom ne menja pravougaonik") {
        RectangleDraft draft(QPointF(0, 0));
        QRectF before = draft.data().rect;

        draft.move(QPointF(0, 0));
        REQUIRERectsEqual(draft.data().rect, before);
    }

    SECTION("move sa negativnim pomakom pomera pravougaonik ispravno") {
        RectangleDraft draft(QPointF(10, 10));
        QRectF before = draft.data().rect;

        draft.move(QPointF(-3, -7));
        QRectF expected = before.translated(QPointF(-3, -7));

        REQUIRERectsEqual(draft.data().rect, expected);
    }

    SECTION("resize pravilno primenjuje QTransform skaliranje") {
        RectangleDraft draft(QPointF(0, 0));
        QRectF before = draft.data().rect;

        QTransform t;
        t.scale(2.0, 3.0);

        draft.resize(t, draft.data());
        QRectF expected = t.mapRect(before);

        REQUIRERectsEqual(draft.data().rect, expected);
    }

    SECTION("resize sa identitet transformacijom ne menja pravougaonik") {
        RectangleDraft draft(QPointF(5, 5));
        QRectF before = draft.data().rect;

        QTransform t; // identitet
        draft.resize(t, draft.data());

        REQUIRERectsEqual(draft.data().rect, before);
    }

    SECTION("resize ignoriše DrawableData koji nije RectangleData") {
        RectangleDraft draft(QPointF(1, 1));
        QRectF pre = draft.data().rect;

        ImageData other;
        other.rect = QRectF(0, 0, 100, 100);

        DrawableData data = other;

        QTransform t;
        t.scale(5, 5);

        draft.resize(t, data);

        REQUIRE(draft.data().rect == pre);
    }

    SECTION("setColor ispravno menja boju ivice") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setColor(Qt::red);

        REQUIRE(draft.data().strokeColor == Qt::red);
    }

    SECTION("setThickness ispravno menja debljinu linije") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setThickness(7.5);

        REQUIRE(draft.data().strokeWidth == Catch::Approx(7.5));
    }

    SECTION("setThickness sa nultom vrednošću") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setThickness(0.0);

        REQUIRE(draft.data().strokeWidth == Catch::Approx(0.0));
    }

    SECTION("lančane operacije move + resize") {
        RectangleDraft draft(QPointF(2, 3));
        draft.move(QPointF(5, 5));

        QTransform t;
        t.scale(2, 2);
        draft.resize(t, draft.data());

        QRectF expected = t.mapRect(
            QRectF(QPointF(2,3), QSizeF(1,1)).translated(QPointF(5,5))
            );
        REQUIRERectsEqual(draft.data().rect, expected);
    }

}
