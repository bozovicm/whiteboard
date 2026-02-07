#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "PolygonItem.hpp"
#include "PolygonDraft.hpp"
#include <QPainter>
using Catch::Approx;

static PolygonData makePolygon() {
    PolygonData d;
    d.points = { QPointF(0,0), QPointF(10,0), QPointF(10,10) };
    d.strokeColor = Qt::black;
    d.fillColor = Qt::red;
    d.strokeWidth = 4.0;
    return d;
}


TEST_CASE("PolygonItem: construct and boundig rect", "[PolygonItem]") {

    SECTION("boundingRect with regular polygon") {
        PolygonItem item(makePolygon());
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }


    SECTION("boundingRect with a single point") {
        PolygonData one;
        one.points = {QPointF(5,5)};
        one.strokeWidth = 2.0;
        PolygonItem item(one);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }
}

TEST_CASE("PolygonItem: sync() changes data", "[PolygonItem]") {
    PolygonItem item(makePolygon());

    SECTION("sync with new polygon") {
        PolygonData newData = makePolygon();
        newData.points.push_back(QPointF(0,10));
        item.sync(newData);

        DrawableData returned = item.getData();
        const auto* poly = std::get_if<PolygonData>(&returned);
        REQUIRE(poly);
        REQUIRE(poly->points.size() == 4);
    }

    SECTION("sync with wrong DD type") {
        StrokeData wrong;
        wrong.points = {{0,0},{1,1}};
        wrong.color = Qt::red;
        wrong.thickness = 1.0;

        REQUIRE_NOTHROW(item.sync(wrong));

        DrawableData returned = item.getData();
        const auto* poly = std::get_if<PolygonData>(&returned);
        REQUIRE(poly);
        REQUIRE(poly->points.size() == 3);
    }

    SECTION("sync with exact same data doesnt change the geometry") {
        PolygonData oldData = makePolygon();
        item.sync(oldData);

        DrawableData returned = item.getData();
        const auto* poly = std::get_if<PolygonData>(&returned);
        REQUIRE(poly);
        REQUIRE(poly->points.size() == oldData.points.size());
    }
}

TEST_CASE("PolygonItem: getData() and getDraft()", "[PolygonItem]") {
    PolygonData data = makePolygon();
    PolygonItem item(data);

    SECTION("getData returns the same data") {
        DrawableData returned = item.getData();
        const auto* poly = std::get_if<PolygonData>(&returned);
        REQUIRE(poly);
        REQUIRE(poly->points.size() == 3);
        REQUIRE(poly->strokeColor == Qt::black);
        REQUIRE(poly->fillColor == Qt::red);
        REQUIRE(poly->strokeWidth == Approx(4.0));
    }

    SECTION("getDraft creates polygondraft with same data") {
        std::unique_ptr<DrawableDraft> draft(item.getDraft());
        REQUIRE(draft);

        PolygonDraft* polyDraft = dynamic_cast<PolygonDraft*>(draft.get());
        REQUIRE(polyDraft != nullptr);
        const PolygonData& d = polyDraft->data();
        REQUIRE(d.points.size() == 3);
        REQUIRE(d.strokeColor == Qt::black);
        REQUIRE(d.fillColor == Qt::red);
        REQUIRE(d.strokeWidth == Approx(4.0));
    }
}

TEST_CASE("PolygonItem: paint() doesnt crash", "[PolygonItem]") {
    PolygonItem item(makePolygon());
    QImage img(100,100,QImage::Format_ARGB32_Premultiplied);
    QPainter painter(&img);
    REQUIRE_NOTHROW(item.paint(&painter, nullptr, nullptr));
}

TEST_CASE("PolygonItem: edge cases", "[PolygonItem]") {

    SECTION("polygon extreme thickness") {
        PolygonData d = makePolygon();
        d.strokeWidth = 1000.0;
        PolygonItem item(d);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }

    SECTION("polygon negative coords") {
        PolygonData d = makePolygon();
        d.points = { QPointF(-10,-10), QPointF(-5,0), QPointF(0,-5) };
        PolygonItem item(d);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }

    SECTION("single point polygon") {
        PolygonData d;
        d.points = { QPointF(42,42) };
        PolygonItem item(d);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);

        std::unique_ptr<DrawableDraft> draft(item.getDraft());
        REQUIRE(draft);
        PolygonDraft* polyDraft = dynamic_cast<PolygonDraft*>(draft.get());
        REQUIRE(polyDraft);
        REQUIRE(polyDraft->data().points.size() == 1);
    }
}
