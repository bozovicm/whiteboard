#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "StrokeDraft.hpp"

TEST_CASE("StrokeDraft: construction and basic data", "[StrokeDraft]") {

    SECTION("constructor with color and thickness initiliaazies emptyp oints") {
        StrokeDraft draft(Qt::red, 5.0);

        auto data = draft.data();

        REQUIRE(data.points.isEmpty());
        REQUIRE(data.color == Qt::red);
        REQUIRE(data.thickness == Catch::Approx(5.0));
    }

    SECTION("copies all data from stroke data") {
        StrokeData input { { {0,0}, {10,10} }, Qt::blue, 3.0 };

        QUuid id = QUuid::createUuid();
        StrokeDraft draft(id, input);

        auto data = draft.data();

        REQUIRE(data.points.size() == 2);
        REQUIRE(data.points[0] == QPointF(0,0));
        REQUIRE(data.points[1] == QPointF(10,10));
        REQUIRE(data.color == Qt::blue);
        REQUIRE(data.thickness == Catch::Approx(3.0));
    }
}

TEST_CASE("StrokeDraft: update() distance filtering", "[StrokeDraft]") {

    SECTION("always add first point") {
        StrokeDraft draft(Qt::black, 2.0);

        draft.update({0, 0});

        REQUIRE(draft.data().points.size() == 1);
        REQUIRE(draft.data().points.first() == QPointF(0, 0));
    }

    SECTION("points ona a distance < mindistance not added") {
        StrokeDraft draft(Qt::black, 2.0, 5.0);

        draft.update({0, 0});
        draft.update({2, 2});

        REQUIRE(draft.data().points.size() == 1);
    }

    SECTION("points further than min distance are added") {
        StrokeDraft draft(Qt::black, 2.0, 5.0);

        draft.update({0, 0});
        draft.update({10, 0});

        REQUIRE(draft.data().points.size() == 2);
        REQUIRE(draft.data().points.last() == QPointF(10, 0));
    }
}

TEST_CASE("StrokeDraft: move()", "[StrokeDraft]") {

    SECTION("move moves all points by a given vector") {
        StrokeDraft draft(Qt::green, 4.0);

        draft.update({1, 1});
        draft.update({2, 2});

        draft.move({10, -5});

        auto points = draft.data().points;

        REQUIRE(points[0] == QPointF(11, -4));
        REQUIRE(points[1] == QPointF(12, -3));
    }
}

TEST_CASE("StrokeDraft: setColor and setThickness", "[StrokeDraft]") {

    SECTION("setColor changes draft color") {
        StrokeDraft draft(Qt::red, 1.0);

        draft.setColor(Qt::yellow);

        REQUIRE(draft.data().color == Qt::yellow);
    }

    SECTION("setThickness changes thickness") {
        StrokeDraft draft(Qt::red, 1.0);

        draft.setThickness(7.5);

        REQUIRE(draft.data().thickness == Catch::Approx(7.5));
    }
}

TEST_CASE("StrokeDraft: toElement()", "[StrokeDraft]") {

    SECTION("toElement creates same Delemeent with thes ame data") {
        StrokeDraft draft(Qt::cyan, 3.0);

        draft.update({0,0});
        draft.update({5,5});

        DrawableElement element = draft.toElement();

        const DrawableData& d = element.data;
        const StrokeData* stroke = std::get_if<StrokeData>(&d);
        REQUIRE(stroke != nullptr);

        REQUIRE(stroke->points.size() == 2);
        REQUIRE(stroke->points[0] == QPointF(0,0));
        REQUIRE(stroke->points[1] == QPointF(5,5));
        REQUIRE(stroke->color == Qt::cyan);
        REQUIRE(stroke->thickness == Catch::Approx(3.0));
    }
}

TEST_CASE("StrokeDraft: resize()", "[StrokeDraft]") {

    SECTION("resize applies transformation to a passed draft") {
        StrokeDraft draft(Qt::black, 2.0);

        draft.update({1,1});
        draft.update({2,2});

        StrokeData original = draft.data();

        QTransform scale;
        scale.scale(2.0, 2.0);

        draft.resize(scale, original);

        auto points = draft.data().points;
        REQUIRE(points[0] == QPointF(2,2));
        REQUIRE(points[1] == QPointF(4,4));
    }

    SECTION("resize ignores wrong dd type") {
        StrokeDraft draft(Qt::black, 2.0);
        draft.update({1,1});

        DrawableData wrongData = CircleData{ QPointF(0,0), 10, Qt::red, 1.0 };

        QTransform t;
        t.scale(10,10);

        REQUIRE_NOTHROW(draft.resize(t, wrongData));
        REQUIRE(draft.data().points[0] == QPointF(1,1));
    }

    SECTION("resize with id transformation") {
        StrokeDraft draft(Qt::black, 2.0);
        draft.update({5,5});
        draft.update({10,10});

        StrokeData original = draft.data();
        QTransform identity;

        draft.resize(identity, original);

        REQUIRE(draft.data().points[0] == QPointF(5,5));
        REQUIRE(draft.data().points[1] == QPointF(10,10));
    }

    SECTION("resize with translation") {
        StrokeDraft draft(Qt::black, 2.0);
        draft.update({0,0});
        draft.update({5,5});

        StrokeData original = draft.data();
        QTransform translate;
        translate.translate(100,200);

        draft.resize(translate, original);

        auto points = draft.data().points;
        REQUIRE(points[0] == QPointF(100,200));
        REQUIRE(points[1] == QPointF(105,205));
    }

    SECTION("resize ") {
        StrokeDraft draft(Qt::black, 2.0);

        StrokeData emptyData { {}, Qt::red, 1.0 };
        QTransform scale;
        scale.scale(5,5);

        REQUIRE_NOTHROW(draft.resize(scale, emptyData));
        REQUIRE(draft.data().points.isEmpty());
    }
}
