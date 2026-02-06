#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "CircleDraft.hpp"

using Catch::Approx;

TEST_CASE("CircleDraft: construction and basic data", "[CircleDraft]") {

    SECTION("constructor with center, basic radius") {
        CircleDraft draft(QPointF(5, 5));
        auto data = draft.data();

        REQUIRE(data.center == QPointF(5,5));
        REQUIRE(data.radius == Approx(1.0));
        REQUIRE(data.strokeWidth == Approx(0.0));
    }

    SECTION("Circle data constructor copies data") {
        CircleData input;
        input.center = QPointF(1,1);
        input.radius = 5;
        input.strokeColor = Qt::red;
        input.strokeWidth = 2.0;

        CircleDraft draft(QUuid::createUuid(), input);
        auto data = draft.data();

        REQUIRE(data.center == QPointF(1,1));
        REQUIRE(data.radius == Approx(5.0));
        REQUIRE(data.strokeColor == Qt::red);
        REQUIRE(data.strokeWidth == Approx(2.0));
    }
}

TEST_CASE("CircleDraft: setColor and setThickness", "[CircleDraft]") {
    CircleDraft draft(QPointF(0,0));

    SECTION("setcolor changes color") {
        draft.setColor(Qt::green);
        REQUIRE(draft.data().strokeColor == Qt::green);
    }

    SECTION("setThickness changes width") {
        draft.setThickness(7.5);
        REQUIRE(draft.data().strokeWidth == Approx(7.5));
    }
}

TEST_CASE("CircleDraft: update()", "[CircleDraft]") {
    CircleDraft draft(QPointF(0,0));

    SECTION("update calculates radius from the center") {
        draft.update(QPointF(3,4));
        REQUIRE(draft.data().radius == Approx(5.0));
    }

    SECTION("update changes radius multiple times") {
        draft.update(QPointF(3,0));
        REQUIRE(draft.data().radius == Approx(3.0));

        draft.update(QPointF(0,4));
        REQUIRE(draft.data().radius == Approx(4.0));
    }
}

TEST_CASE("CircleDraft: move()", "[CircleDraft]") {
    CircleDraft draft(QPointF(1,1));
    draft.move(QPointF(10,20));

    REQUIRE(draft.data().center == QPointF(11,21));
}

TEST_CASE("CircleDraft: resize()", "[CircleDraft]") {

    SECTION("resize applies scaling to passed data") {
        CircleData data;
        data.center = QPointF(1,1);
        data.radius = 2;

        CircleDraft draft(QUuid::createUuid(), data);

        QTransform t;
        t.scale(2,2);

        draft.resize(t, data);

        REQUIRE(draft.data().center == QPointF(2,2));
        REQUIRE(draft.data().radius == Approx(4.0));
    }

    SECTION("resize ignores wrong dd type") {
        CircleDraft draft(QPointF(0,0));

        StrokeData wrong;
        wrong.points = {{0,0},{1,1}};
        wrong.color = Qt::red;
        wrong.thickness = 2.0;

        QTransform t;
        t.scale(10,10);

        REQUIRE_NOTHROW(draft.resize(t, wrong));
        REQUIRE(draft.data().center == QPointF(0,0));
        REQUIRE(draft.data().radius == Approx(1.0));
    }

    SECTION("resize with id transform does not change the center") {
        CircleDraft draft(QPointF(3,4));
        CircleData data = draft.data();

        QTransform identity;
        draft.resize(identity, data);

        REQUIRE(draft.data().center == QPointF(3,4));
        REQUIRE(draft.data().radius == Approx(1.0));
    }

    SECTION("resize with translation") {
        CircleDraft draft(QPointF(1,1));
        CircleData data = draft.data();

        QTransform translate;
        translate.translate(100,200);

        draft.resize(translate, data);

        REQUIRE(draft.data().center == QPointF(101,201));
        REQUIRE(draft.data().radius == Approx(1.0));
    }

    SECTION("resize with scaling") {
        CircleDraft draft(QPointF(2,3));
        CircleData data = draft.data();

        QTransform scale;
        scale.scale(3,3);

        draft.resize(scale, data);

        REQUIRE(draft.data().center == QPointF(6,9));
        REQUIRE(draft.data().radius == Approx(3.0));
    }

    SECTION("resize on an empty circle (radius = 0)") {
        CircleData empty;
        empty.center = QPointF(0,0);
        empty.radius = 0;

        CircleDraft draft(QPointF(5,5));
        QTransform t;
        t.scale(10,10);

        REQUIRE_NOTHROW(draft.resize(t, empty));
        REQUIRE(draft.data().center == QPointF(0,0));
        REQUIRE(draft.data().radius == Approx(0.0));
    }
}

TEST_CASE("CircleDraft: toElement()", "[CircleDraft]") {
    CircleDraft draft(QPointF(1,1));
    draft.update(QPointF(4,5));

    DrawableElement elem = draft.toElement();

    auto data = std::get_if<CircleData>(&elem.data);

    REQUIRE(data);
    REQUIRE(data->center == draft.data().center);
    REQUIRE(data->radius == Approx(draft.data().radius));
}
