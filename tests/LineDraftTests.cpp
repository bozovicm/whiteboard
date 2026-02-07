#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <QSignalSpy>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "LineDraft.hpp"
#include "LineItem.hpp"
#include "ToolManager.hpp"
#include "PageScene.hpp"

static constexpr qreal EPSILON = 0.0001;

TEST_CASE("LineDraft: Constructor with color and thickness", "[LineDraft][Construction]") {
    // Arrange
    QColor expectedColor(Qt::red);
    qreal expectedThickness = 3.5;

    // Act
    LineDraft draft(expectedColor, expectedThickness);

    // Assert
    qDebug() << "yes linedraft";
    auto data = draft.data();
    REQUIRE(data.color == expectedColor);
    REQUIRE(data.thickness == expectedThickness);
    REQUIRE(draft.elementId().isNull() == false);
}

TEST_CASE("LineDraft: Constructor with LineData", "[LineDraft][Construction]") {
    // Arrange
    QVector<QPointF> points = {QPointF(0, 0), QPointF(10, 10)};
    QColor color(Qt::blue);
    qreal thickness = 2.0;
    QPointF start(0, 0);
    QPointF end(10, 10);
    LineData lineData{points, color, thickness, start, end};

    // Act
    LineDraft draft (QUuid::createUuid(),lineData);

    // Assert
    auto data = draft.data();
    REQUIRE(data.points == points);
    REQUIRE(data.color == color);
    REQUIRE(data.thickness == thickness);
    REQUIRE(data.start == start);
    REQUIRE(data.end == end);
}

TEST_CASE("LineDraft: begin sets start and end points", "[LineDraft][Operations]") {
    // Arrange
    LineDraft draft(Qt::black, 2.0);
    QPointF startPoint(5.0, 5.0);

    // Act
    draft.begin(startPoint);

    // Assert
    auto data = draft.data();
    REQUIRE(data.start == startPoint);
    REQUIRE(data.end == startPoint);
}

TEST_CASE("LineDraft: update modifies end point", "[LineDraft][Operations]") {
    // Arrange
    LineDraft draft(Qt::black, 2.0);
    QPointF startPoint(0, 0);
    QPointF newEnd(15, 25);

    draft.begin(startPoint);

    // Act
    draft.update(newEnd);

    // Assert
    auto data = draft.data();
    REQUIRE(data.end == newEnd);
    REQUIRE(data.start == startPoint);
}

TEST_CASE("LineDraft: multiple updates maintain start point", "[LineDraft][Operations]") {
    // Arrange
    LineDraft draft(Qt::black, 2.0);
    QPointF startPoint(10, 10);
    QPointF point1(20, 20);
    QPointF point2(30, 30);
    QPointF point3(40, 40);

    draft.begin(startPoint);

    // Act
    draft.update(point1);
    draft.update(point2);
    draft.update(point3);

    // Assert
    auto data = draft.data();
    REQUIRE(data.start == startPoint);
    REQUIRE(data.end == point3);
}

TEST_CASE("LineDraft: toElement returns correct DrawableElement", "[LineDraft][Conversion]") {
    // Arrange
    QColor color(Qt::green);
    qreal thickness = 1.5;
    LineDraft draft(color, thickness);
    QPointF start(100, 100);
    QPointF end(200, 200);

    draft.begin(start);
    draft.update(end);

    // Act
    DrawableElement element = draft.toElement();

    // Assert
    REQUIRE(element.id == draft.elementId());

    auto lineData = std::get<LineData>(element.data);
    REQUIRE(lineData.color == color);
    REQUIRE(lineData.thickness == thickness);
    REQUIRE(lineData.start == start);
    REQUIRE(lineData.end == end);
}

TEST_CASE("LineDraft: elementId is unique for each instance", "[LineDraft][Identity]") {
    // Arrange & Act
    LineDraft draft1(Qt::black, 1.0);
    LineDraft draft2(Qt::black, 1.0);
    LineDraft draft3(Qt::black, 1.0);

    // Assert
    REQUIRE(draft1.elementId() != draft2.elementId());
    REQUIRE(draft1.elementId() != draft3.elementId());
    REQUIRE(draft2.elementId() != draft3.elementId());
}

TEST_CASE("LineDraft: update before begin does nothing", "[LineDraft][Edge]") {
    LineDraft draft(Qt::black, 2);
    QPointF point(20,20);
    draft.update(point);

    auto data = draft.data();

    REQUIRE(data.start == QPointF(0,0));
    REQUIRE(data.end == point);
}

TEST_CASE("LineDraft: begin twice resets start", "[LineDraft][State]") {
    LineDraft draft(Qt::black, 2);
    draft.begin(QPointF(0,0));
    draft.update(QPointF(10,10));
    draft.begin(QPointF(50,50));

    auto data = draft.data();
    REQUIRE(data.start == QPointF(50,50));
    REQUIRE(data.end == QPointF(50,50));
}

TEST_CASE("LineDraft: zero-length line allowed", "[LineDraft][Edge]") {
    LineDraft draft(Qt::black, 2);
    draft.begin(QPointF(10,10));
    draft.update(QPointF(10,10));

    auto element = draft.toElement();
    auto data = std::get<LineData>(element.data);
    REQUIRE(data.start == data.end);
}

TEST_CASE("LineDraft: setColor updates color", "[LineDraft][Style]") {
    LineDraft draft(Qt::black, 2);

    QColor newColor = Qt::red;
    draft.setColor(newColor);

    auto data = draft.data();
    REQUIRE(data.color == newColor);
}

TEST_CASE("LineDraft: setThickness updates thickness", "[LineDraft][Style]") {
    LineDraft draft(Qt::black, 2);

    qreal newWidth = 6.5;
    draft.setThickness(newWidth);

    auto data = draft.data();
    REQUIRE(data.thickness == Catch::Approx(newWidth));
}


TEST_CASE("LineDraft: resize maps start/end by transform", "[LineDraft][Resize]") {
    // Arrange
    QPointF start(0, 0);
    QPointF end(10, 5);
    LineData lineData{
        {start, end},
        Qt::blue,
        2.0,
        start,
        end
    };
    LineDraft draft(QUuid::createUuid(), lineData);

    QTransform t;
    t.translate(100, 50);
    t.scale(2.0, 0.5);

    // Act
    draft.resize(t, lineData);

    // Assert
    auto data = draft.data();
    REQUIRE(data.start == t.map(start));
    REQUIRE(data.end   == t.map(end));
}



