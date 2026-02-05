#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <QObject>
#include <QSignalSpy>
#include <QUuid>
#include <QDebug>

#include <QGraphicsSceneMouseEvent>
#include "LineTool.hpp"
#include "PageScene.hpp"
#include "LineItem.hpp"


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

TEST_CASE("LineTool: draws a line from press to release", "[LineTool]") {
    // Arrange
    SceneFixture f;
    LineTool tool;

    QPointF start(0, 0);
    QPointF end(100, 50);

    auto* press = makeMouseEvent(QEvent::GraphicsSceneMousePress, start);
    auto* move  = makeMouseEvent(QEvent::GraphicsSceneMouseMove, end);
    auto* release = makeMouseEvent(QEvent::GraphicsSceneMouseRelease, end);

    // Act
    tool.onMousePress(press, f.scene);
    tool.onMouseMove(move, f.scene);
    tool.onMouseRelease(release, f.scene);

    // Assert
    REQUIRE(f.scene->items().size() == 1);

    auto* item = dynamic_cast<LineItem*>(f.scene->items().first());
    REQUIRE(item != nullptr);

    LineData data = std::get<LineData>(item->getData());
    REQUIRE(data.start == start);
    REQUIRE(data.end == end);
}

TEST_CASE("LineTool: release without press does nothing", "[LineTool][Edge]") {
    SceneFixture f;
    LineTool tool;

    auto* release = makeMouseEvent(QEvent::GraphicsSceneMouseRelease, QPointF(10,10));
    tool.onMouseRelease(release, f.scene);

    REQUIRE(f.scene->items().empty());
}

TEST_CASE("LineTool: draws multiple lines", "[LineTool][Multi]") {
    SceneFixture f;
    LineTool tool;

    auto draw = [&](QPointF a, QPointF b) {
        tool.onMousePress(makeMouseEvent(QEvent::GraphicsSceneMousePress, a), f.scene);
        tool.onMouseMove(makeMouseEvent(QEvent::GraphicsSceneMouseMove, b), f.scene);
        tool.onMouseRelease(makeMouseEvent(QEvent::GraphicsSceneMouseRelease, b), f.scene);
    };

    draw({0,0},{10,10});
    draw({20,20},{30,30});
    draw({40,40},{50,50});

    REQUIRE(f.scene->items().size() == 3);
}
