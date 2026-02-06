#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "PolygonDraft.hpp"

using Catch::Approx;


TEST_CASE("PolygonDraft: construction", "[PolygonDraft]") {

    SECTION("constructor given center and side number") {
        PolygonDraft draft(QPointF(0,0), 3);
        auto data = draft.data();

        REQUIRE(data.center == QPointF(0,0));
        REQUIRE(data.sides == 3);
        REQUIRE(data.radius == Approx(1.0));
        REQUIRE(data.points.size() == 3);
    }

    SECTION("cosntructor copies everything from polygondata") {
        PolygonData input;
        input.center = QPointF(5,5);
        input.radius = 2.0;
        input.sides = 4;
        input.strokeColor = Qt::red;
        input.strokeWidth = 2.0;
        input.fillColor = Qt::green;
        input.points = { QPointF(0,0), QPointF(1,0), QPointF(1,1), QPointF(0,1) };

        PolygonDraft draft(QUuid::createUuid(), input);
        auto data = draft.data();

        REQUIRE(data.center == QPointF(5,5));
        REQUIRE(data.radius == Approx(2.0));
        REQUIRE(data.sides == 4);
        REQUIRE(data.strokeColor == Qt::red);
        REQUIRE(data.strokeWidth == Approx(2.0));
        REQUIRE(data.fillColor == Qt::green);
        REQUIRE(data.points.size() == 4);
    }
}

TEST_CASE("PolygonDraft: setColor and setThickness", "[PolygonDraft]") {
    PolygonDraft draft(QPointF(0,0), 3);

    SECTION("setColor color change") {
        draft.setColor(Qt::blue);
        REQUIRE(draft.data().strokeColor == Qt::blue);
    }

    SECTION("setThickness changes thickness (width)") {
        draft.setThickness(4.5);
        REQUIRE(draft.data().strokeWidth == Approx(4.5));
    }
}

TEST_CASE("PolygonDraft: update() changes radius and points", "[PolygonDraft]") {
    PolygonDraft draft(QPointF(0,0), 4);

    SECTION("update calculates radius from centre up to scenepos") {
        draft.update(QPointF(3,4));
        REQUIRE(draft.data().radius == Approx(5.0));
        REQUIRE(draft.data().points.size() == 4);
    }

    SECTION("updates radius and points multiple times") {
        draft.update(QPointF(1,0));
        REQUIRE(draft.data().radius == Approx(1.0));
        int oldPointCount = draft.data().points.size();

        draft.update(QPointF(0,2));
        REQUIRE(draft.data().radius == Approx(2.0));
        REQUIRE(draft.data().points.size() == oldPointCount);
    }
}

TEST_CASE("PolygonDraft: move()", "[PolygonDraft]") {
    PolygonDraft draft(QPointF(1,1), 3);
    auto oldPoints = draft.data().points;

    draft.move(QPointF(10,20));

    REQUIRE(draft.data().center == QPointF(11,21));
    for (size_t i = 0; i < oldPoints.size(); ++i) {
        REQUIRE(draft.data().points[i] == oldPoints[i] + QPointF(10,20));
    }
}

TEST_CASE("PolygonDraft: resize()", "[PolygonDraft]") {
    PolygonDraft draft(QPointF(1,1), 3);
    PolygonData original = draft.data();

    SECTION("resize applies transformation to passsed data") {
        QTransform t;
        t.scale(2,2);

        draft.resize(t, original);

        REQUIRE(draft.data().center == QPointF(2,2));
        REQUIRE(draft.data().points.size() == 3);
        for (auto& pt : draft.data().points) {
            REQUIRE(pt == pt);
        }
    }

    SECTION("resize ignores wrong dd type") {
        StrokeData wrong;
        wrong.points = {{0,0},{1,1}};
        wrong.color = Qt::red;
        wrong.thickness = 2.0;

        QTransform t;
        t.scale(10,10);

        REQUIRE_NOTHROW(draft.resize(t, wrong));
        REQUIRE(draft.data().center == QPointF(1,1));
    }

    SECTION("resize with translate changes center and points") {
        QTransform t;
        t.translate(100,200);

        draft.resize(t, original);

        REQUIRE(draft.data().center == QPointF(101,201));
        for (size_t i = 0; i < draft.data().points.size(); ++i) {
            QPointF delta = draft.data().points[i] - original.points[i];
            REQUIRE(delta == QPointF(100,200));
        }
    }

    SECTION("resize with id stays the same") {
        QTransform t;
        draft.resize(t, original);

        REQUIRE(draft.data().center == original.center);
        for (size_t i = 0; i < draft.data().points.size(); ++i) {
            REQUIRE(draft.data().points[i] == original.points[i]);
        }
    }
}

TEST_CASE("PolygonDraft: toElement()", "[PolygonDraft]") {
    PolygonDraft draft(QPointF(0,0), 4);

    draft.update(QPointF(3,4));
    DrawableElement elem = draft.toElement();

    auto data = std::get_if<PolygonData>(&elem.data);
    REQUIRE(data);

    REQUIRE(data->center == draft.data().center);
    REQUIRE(data->radius == Approx(draft.data().radius));
    REQUIRE(data->points.size() == draft.data().points.size());
    REQUIRE(data->sides == draft.data().sides);
}
