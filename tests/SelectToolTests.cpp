#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <QObject>
#include <QSignalSpy>
#include <QUuid>
#include <QDebug>

#include <QGraphicsSceneMouseEvent>
#include "LineTool.hpp"
#include "PageScene.hpp"
#include "SelectTool.hpp"
#include "DrawableFactory.hpp"


inline QGraphicsSceneMouseEvent* makeMouseEvent(
    QEvent::Type type,
    const QPointF& scenePos)
{
    auto* e = new QGraphicsSceneMouseEvent(type);
    e->setScenePos(scenePos);
    e->setButton(Qt::LeftButton);
    e->setButtons(Qt::LeftButton);
    return e;
}

struct SceneFixture {
    PageScene* scene;

    SceneFixture() {
        scene = new PageScene(PageSize::A4(), PageTheme::Light(), 0);
    }

    ~SceneFixture() {
        delete scene;
    }
};

TEST_CASE("SelectTool: selects and moves an item", "[SelectTool]") {
    //Arrange
    SceneFixture f;


    QPointF originalStart = QPointF(0,0);
    QPointF originalEnd = QPointF(100, 0);

    LineData lineData{
        {QPointF(0, 0), QPointF(100, 0)},
        Qt::black,
        10.0,
        originalStart,
        originalEnd
    };

    DrawableElement element(QUuid::createUuid(), lineData);

    auto* item = DrawableFactory::create(element);
    f.scene->addItem(item);


    QPointF originalPos = item->pos();
    SelectTool tool;

    QPointF start = QPointF(50,0);
    QPointF end = QPointF(160,160);

    auto* press   = makeMouseEvent(QEvent::GraphicsSceneMousePress, start);
    auto* move    = makeMouseEvent(QEvent::GraphicsSceneMouseMove,  end);
    auto* release = makeMouseEvent(QEvent::GraphicsSceneMouseRelease, end);

    //Act
    tool.onMousePress(press, f.scene);
    tool.onMouseMove(move, f.scene);
    tool.onMouseRelease(release, f.scene);
    //qDebug() <<item->pos().x() << " " << item->pos().y();
    DrawableData data = item->getData();
    LineData _data;
    if (const auto* lineData = std::get_if<LineData>(&data))
        _data = *lineData;

    QPointF delta = end - start;
    QPointF finalStart = originalStart + delta;
    QPointF finalEnd = originalEnd + delta;

    //Assert
    REQUIRE(_data.start.x() == finalStart.x());
    REQUIRE(_data.end.x() == finalEnd.x());
    REQUIRE(_data.start.y() == finalStart.y());
    REQUIRE(_data.end.y() == finalEnd.y());
}
TEST_CASE("SelectTool: resizes item via corner handle", "[SelectTool][Resize]") {
    // Arrange
    SceneFixture f;

    DrawableElement element(
        QUuid::createUuid(),
        RectangleData{ QRectF(0,0,50,50) }
        );
    auto* item = DrawableFactory::create(element);
    f.scene->addItem(item);

    SelectTool tool;

    QRectF before = item->boundingRect();

    auto* press = makeMouseEvent(QEvent::GraphicsSceneMousePress, QPointF(50,50));
    auto* move  = makeMouseEvent(QEvent::GraphicsSceneMouseMove, QPointF(100,100));
    auto* release = makeMouseEvent(QEvent::GraphicsSceneMouseRelease, QPointF(100,100));

    // Act
    tool.onMousePress(press, f.scene);
    tool.onMouseMove(move, f.scene);
    tool.onMouseRelease(release, f.scene);

    QRectF after = item->boundingRect();

    // Assert
    REQUIRE(after.width() > before.width());
    REQUIRE(after.height() > before.height());
}


TEST_CASE("SelectTool: clicking empty space clears selection", "[SelectTool][Selection]") {
    SceneFixture f;

    auto* item = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        RectangleData{ QRectF(0,0,50,50) }));
    f.scene->addItem(item);
    item->setSelected(true);

    SelectTool tool;
    tool.onMousePress(makeMouseEvent(QEvent::GraphicsSceneMousePress, QPointF(200,200)), f.scene);

    REQUIRE(item->isSelected() == false);
}

TEST_CASE("SelectTool: dragging without selection does nothing", "[SelectTool][Edge]") {
    SceneFixture f;
    SelectTool tool;

    auto* item = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        RectangleData{ QRectF(0,0,50,50) }));
    f.scene->addItem(item);

    auto before = item->pos();

    tool.onMousePress(makeMouseEvent(QEvent::GraphicsSceneMousePress, QPointF(200,200)), f.scene);
    tool.onMouseMove(makeMouseEvent(QEvent::GraphicsSceneMouseMove, QPointF(300,300)), f.scene);
    tool.onMouseRelease(makeMouseEvent(QEvent::GraphicsSceneMouseRelease, QPointF(300,300)), f.scene);

    REQUIRE(item->pos() == before);
}

TEST_CASE("SelectTool: selects topmost item when overlapping", "[SelectTool][ZOrder]") {
    SceneFixture f;



    QPointF originalStart = QPointF(0,0);
    QPointF originalEnd = QPointF(100, 0);

    LineData lineData{
        {QPointF(0, 0), QPointF(100, 0)},
        Qt::black,
        10.0,
        originalStart,
        originalEnd
    };

    auto* back = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        lineData));
    auto* front = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        lineData));


    f.scene->addItem(back);
    f.scene->addItem(front);

    SelectTool tool;
    tool.onMousePress(makeMouseEvent(QEvent::GraphicsSceneMousePress, QPointF(50,0)), f.scene);

    REQUIRE(front->isSelected());
    REQUIRE(!back->isSelected());
}

