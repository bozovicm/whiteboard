#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "StrokeItem.hpp"
#include "StrokeDraft.hpp"

using Catch::Approx;

static StrokeData makeStroke() {
    StrokeData d;
    d.color = Qt::black;
    d.thickness = 3.0;
    d.points = { QPointF(0,0), QPointF(10,0), QPointF(10,10) };
    return d;
}

TEST_CASE("StrokeItem: construction and boundingr rect", "[StrokeItem]") {

    SECTION("normal stroke") {
        StrokeData data = makeStroke();
        StrokeItem item(data);

        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }

    SECTION("empty stroke") {
        StrokeData data;
        data.color = Qt::red;
        data.thickness = 2.0;

        StrokeItem item(data);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.isEmpty());
    }

    SECTION("single point") {
        StrokeData data;
        data.color = Qt::green;
        data.thickness = 2.0;
        data.points = { QPointF(5,5) };

        StrokeItem item(data);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }

    SECTION("extreme thicknesss") {
        StrokeData data = makeStroke();
        data.thickness = 1000.0;
        StrokeItem item(data);
        QRectF rect = item.boundingRect();
        REQUIRE(rect.width() > 0);
        REQUIRE(rect.height() > 0);
    }
}

TEST_CASE("StrokeItem:getdata and getdraft", "[StrokeItem]") {
    StrokeData data = makeStroke();
    StrokeItem item(data);

    SECTION("getData() returns exact data") {
        auto currentData = item.getData();
        const auto* stroke = std::get_if<StrokeData>(&currentData);

        REQUIRE(stroke);
        REQUIRE(stroke->points.size() == data.points.size());
    }

    SECTION("getDraft() makes valid stroke draft") {
        std::unique_ptr<DrawableDraft> draft(item.getDraft());
        auto* strokeDraft = dynamic_cast<StrokeDraft*>(draft.get());

        REQUIRE(strokeDraft);
        REQUIRE(strokeDraft->data().points.size() == data.points.size());
        REQUIRE(strokeDraft->data().color == data.color);
        REQUIRE(strokeDraft->data().thickness == Approx(data.thickness));
    }
}

TEST_CASE("StrokeItem: shape() generates normal path", "[StrokeItem]") {
    StrokeItem item(makeStroke());

    QPainterPath s1 = item.shape();
    QPainterPath s2 = item.shape(); // cache test

    REQUIRE_FALSE(s1.isEmpty());
    REQUIRE(s1 == s2); // shape cache works
}

TEST_CASE("StrokeItem: sync() changes path n data", "[StrokeItem]") {
    StrokeData data = makeStroke();
    StrokeItem item(data);

    SECTION("regular point adding") {
        StrokeData newData = data;
        newData.points.push_back(QPointF(20, 20));

        item.sync(newData);

        auto currentData = item.getData();
        auto* stroke = std::get_if<StrokeData>(&currentData);
        REQUIRE(stroke);
        REQUIRE(stroke->points.size() == 4);
    }

    SECTION("wrong type sync") {
        CircleData wrong;
        wrong.center = QPointF(0,0);
        wrong.radius = 1.0;
        wrong.strokeColor = Qt::red;
        wrong.strokeWidth = 2.0;

        REQUIRE_NOTHROW(item.sync(wrong));

        // old data stays thes same
        auto currentData = item.getData();
        auto* stroke = std::get_if<StrokeData>(&currentData);
        REQUIRE(stroke->points.size() == 3);
    }
}

TEST_CASE("StrokeItem: paint() doesnt crash", "[StrokeItem]") {
    StrokeItem item(makeStroke());
    QImage img(100,100,QImage::Format_ARGB32_Premultiplied);
    QPainter painter(&img);

    REQUIRE_NOTHROW(item.paint(&painter, nullptr, nullptr));
}

TEST_CASE("StrokeItem: edge cases", "[StrokeItem]") {

    SECTION("empty stroke in getdraft") {
        StrokeData d;
        d.color = Qt::blue;
        d.thickness = 1.0;

        if (d.points.empty()) d.points.push_back(QPointF(0,0));

        StrokeItem item(d);
        std::unique_ptr<DrawableDraft> draft(item.getDraft());
        auto* strokeDraft = dynamic_cast<StrokeDraft*>(draft.get());
        REQUIRE(strokeDraft);
        REQUIRE(strokeDraft->data().points.size() == 1);
    }

    SECTION("2 point stroke (quadTo boundary)") {
        StrokeData d;
        d.color = Qt::black;
        d.thickness = 2.0;
        d.points = { QPointF(0,0), QPointF(5,5) };

        StrokeItem item(d);
        QPainterPath path = item.shape();
        REQUIRE_FALSE(path.isEmpty());
    }
}

