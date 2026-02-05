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

TEST_CASE("LineItem: Constructor with LineData", "[LineItem][Construction]") {
    // Arrange
    QUuid elementId = QUuid::createUuid();
    QVector<QPointF> points = {QPointF(0, 0), QPointF(50, 50)};
    QColor color(Qt::magenta);
    qreal thickness = 3.0;
    QPointF start(0, 0);
    QPointF end(50, 50);
    LineData lineData{points, color, thickness, start, end};

    // Act
    LineItem item(elementId, lineData);

    // Assert

    REQUIRE(item.elementId() == elementId);
    REQUIRE(item.isSelected() == false);
    REQUIRE(item.flags() & QGraphicsItem::ItemIsSelectable);
    REQUIRE(item.flags() & QGraphicsItem::ItemIsMovable);
}

/*
TEST_CASE("LineItem: Constructor without elementId", "[LineItem][Construction]") {
    // Arrange
    LineData lineData{
        {QPointF(0, 0), QPointF(100, 0)},
        Qt::black,
        2.0,
        QPointF(0, 0),
        QPointF(100, 0)
    };

    // Act
    LineItem item(lineData);

    // Assert
    REQUIRE(item.elementId().isNull() == false);
    REQUIRE(item.flags() & QGraphicsItem::ItemIsSelectable);
    REQUIRE(item.flags() & QGraphicsItem::ItemIsMovable);
}*/

TEST_CASE("LineItem: boundingRect includes stroke width", "[LineItem][Geometry]") {
    // Arrange
    LineData lineData{
        {QPointF(10, 10), QPointF(110, 110)},
        Qt::black,
        5.0,  // thickness
        QPointF(10, 10),
        QPointF(110, 110)
    };
    LineItem item(lineData);

    // Act
    QRectF bounds = item.boundingRect();

    // Assert
    // Should include margin for stroke thickness (5.0 thickness + margin)
    REQUIRE(bounds.left() <= 10.0);
    REQUIRE(bounds.top() <= 10.0);
    REQUIRE(bounds.right() >= 110.0);
    REQUIRE(bounds.bottom() >= 110.0);
    REQUIRE(bounds.width() > 100.0);  // More than line length due to stroke
    REQUIRE(bounds.height() > 100.0); // More than line length due to stroke
}

TEST_CASE("LineItem: getData returns correct LineData", "[LineItem][DataAccess]") {
    // Arrange
    QVector<QPointF> points = {QPointF(5, 5), QPointF(15, 15)};
    QColor color(Qt::cyan);
    qreal thickness = 4.0;
    QPointF start(5, 5);
    QPointF end(15, 15);
    LineData expectedData{points, color, thickness, start, end};

    LineItem item(expectedData);

    // Act
    DrawableData data = item.getData();

    // Assert
    auto lineData = std::get<LineData>(data);
    REQUIRE(lineData.points == points);
    REQUIRE(lineData.color == color);
    REQUIRE(lineData.thickness == thickness);
    REQUIRE(lineData.start == start);
    REQUIRE(lineData.end == end);
}

TEST_CASE("LineItem: sync updates data correctly", "[LineItem][DataUpdate]") {
    // Arrange
    LineData initialData{
        {QPointF(0, 0), QPointF(10, 10)},
        Qt::black,
        1.0,
        QPointF(0, 0),
        QPointF(10, 10)
    };
    LineItem item(initialData);

    LineData newData{
        {QPointF(20, 20), QPointF(30, 30)},
        Qt::red,
        3.0,
        QPointF(20, 20),
        QPointF(30, 30)
    };
    DrawableData drawableData = newData;

    // Act
    item.sync(drawableData);

    // Assert
    auto updatedData = std::get<LineData>(item.getData());
    REQUIRE(updatedData.points == newData.points);
    REQUIRE(updatedData.color == newData.color);
    REQUIRE(updatedData.thickness == newData.thickness);
    REQUIRE(updatedData.start == newData.start);
    REQUIRE(updatedData.end == newData.end);
}

TEST_CASE("LineItem: sync with wrong variant type does nothing", "[LineItem][DataUpdate]") {
    // Arrange
    LineData initialData{
        {QPointF(0, 0), QPointF(10, 10)},
        Qt::black,
        1.0,
        QPointF(0, 0),
        QPointF(10, 10)
    };
    LineItem item(initialData);

    StrokeData wrongData{
        {QPointF(100, 100)},
        Qt::blue,
        2.0
    };
    DrawableData drawableData = wrongData;

    // Act
    item.sync(drawableData);

    // Assert (data should remain unchanged)
    auto currentData = std::get<LineData>(item.getData());
    REQUIRE(currentData.points == initialData.points);
    REQUIRE(currentData.color == initialData.color);
    REQUIRE(currentData.thickness == initialData.thickness);
}

TEST_CASE("LineItem: getDraft returns correct LineDraft", "[LineItem][Draft]") {
    // Arrange
    LineData lineData{
        {QPointF(25, 25), QPointF(75, 75)},
        Qt::darkGreen,
        2.5,
        QPointF(25, 25),
        QPointF(75, 75)
    };
    LineItem item(lineData);

    // Act
    std::unique_ptr<DrawableDraft> draft(item.getDraft());

    // Assert
    REQUIRE(draft != nullptr);
    auto lineDraft = dynamic_cast<LineDraft*>(draft.get());
    REQUIRE(lineDraft != nullptr);

    auto draftData = lineDraft->data();
    REQUIRE(draftData.points == lineData.points);
    REQUIRE(draftData.color == lineData.color);
    REQUIRE(draftData.thickness == lineData.thickness);
    REQUIRE(draftData.start == lineData.start);
    REQUIRE(draftData.end == lineData.end);
}

TEST_CASE("LineItem: shape includes stroke width", "[LineItem][Geometry]") {
    // Arrange
    LineData lineData{
        {QPointF(0, 0), QPointF(50, 0)},
        Qt::black,
        4.0,
        QPointF(0, 0),
        QPointF(50, 0)
    };
    LineItem item(lineData);

    // Act
    QPainterPath shape = item.shape();

    // Assert
    QRectF shapeBounds = shape.boundingRect();
    // Shape should be wider than just the line due to thickness + 4 margin
    REQUIRE(shapeBounds.height() > 4.0);
}

TEST_CASE("LineItem: elementId can be set and retrieved", "[LineItem][Identity]") {
    // Arrange
    LineItem item(LineData{});
    QUuid expectedId = QUuid::createUuid();

    // Act
    item.elementId(expectedId);

    // Assert
    REQUIRE(item.elementId() == expectedId);
}


TEST_CASE("LineItem: sync does not change elementId", "[LineItem][Identity]") {
    LineItem item(LineData{});
    QUuid id = item.elementId();

    LineData newData{{}, Qt::red, 5, {}, {}};
    item.sync(newData);

    REQUIRE(item.elementId() == id);
}
