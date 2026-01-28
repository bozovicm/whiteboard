#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "RectangleDraft.hpp"
#include "DrawableData.hpp"
#include "DrawableElement.hpp"

#include <QPointF>
#include <QRectF>
#include <QColor>

TEST_CASE("RectangleDraft", "[class]") {


    SECTION("Konstruktor sa pocetnom tackom inicijalizuje pravougaonik dimenzija 1x1") {
        const QPointF startPos(10.0, 20.0);

        RectangleDraft draft(startPos);
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == startPos);
        REQUIRE(rect.width() == Approx(1.0));
        REQUIRE(rect.height() == Approx(1.0));
    }

    SECTION("Konstruktor sa negativnim koordinatama radi") {
        RectangleDraft draft(QPointF(-5, -10));
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == QPointF(-5, -10));
        REQUIRE(rect.width() == Approx(1.0));
        REQUIRE(rect.height() == Approx(1.0));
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

        REQUIRE(rect.x() == Approx(newRect.x()));
        REQUIRE(rect.y() == Approx(newRect.y()));
        REQUIRE(rect.width() == Approx(newRect.width()));
        REQUIRE(rect.height() == Approx(newRect.height()));
    }

    SECTION("setStyle postavlja boju ivice i debljinu linije") {
        RectangleDraft draft(QPointF(0, 0));
        const QColor color = Qt::blue;
        const qreal thickness = 4.5;

        draft.setStyle(color, thickness);
        const RectangleData& data = draft.data();

        REQUIRE(data.strokeColor == color);
        REQUIRE(data.strokeWidth == Approx(thickness));
    }

    SECTION("toElement kreira DrawableElement sa istim RectangleData") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setStyle(Qt::green, 2.0);
        draft.update(QPointF(10, 10));

        DrawableElement element = draft.toElement();
        const auto& data = std::get<RectangleData>(element.data);

        REQUIRE(data.rect.x() == Approx(draft.data().rect.x()));
        REQUIRE(data.rect.y() == Approx(draft.data().rect.y()));
        REQUIRE(data.rect.width() == Approx(draft.data().rect.width()));
        REQUIRE(data.rect.height() == Approx(draft.data().rect.height()));
        REQUIRE(data.strokeColor == draft.data().strokeColor);
        REQUIRE(data.strokeWidth == Approx(draft.data().strokeWidth));


        const RectangleData& original = draft.data();
        REQUIRE(original.rect == draft.data().rect);
    }


    SECTION("update sa istom tackom ne menja dimenzije") {
        RectangleDraft draft(QPointF(5, 5));
        draft.update(QPointF(5, 5));
        const QRectF rect = draft.data().rect;

        REQUIRE(rect.topLeft() == QPointF(5, 5));
        REQUIRE(rect.width() == Approx(0.0));
        REQUIRE(rect.height() == Approx(0.0));
    }

    SECTION("setStyle sa 0 debljinom radi") {
        RectangleDraft draft(QPointF(0, 0));
        draft.setStyle(Qt::red, 0.0);
        const RectangleData& data = draft.data();

        REQUIRE(data.strokeWidth == Approx(0.0));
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
        REQUIRE(elemData.strokeWidth == Approx(oldData.strokeWidth));
    }
}
