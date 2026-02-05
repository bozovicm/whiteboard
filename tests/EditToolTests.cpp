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
#include "EditTool.hpp"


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

TEST_CASE("EditTool: changes element color", "[EditTool][Color]") {
    // Arrange
    SceneFixture f;

    DrawableElement element(
        QUuid::createUuid(),
        LineData{
            {QPointF(0,0), QPointF(10,10)},
            Qt::black,
            2,
            QPointF(0,0),
            QPointF(10,10)
        }
        );

    auto* item = DrawableFactory::create(element);
    f.scene->addItem(item);

    EditTool tool;
    QColor newColor = Qt::red;
    tool.setColor(newColor);

    //auto* press = makeMouseEvent(QEvent::GraphicsSceneMousePress, QPointF(5,5));
    //auto* release = makeMouseEvent(QEvent::GraphicsSceneMouseRelease, QPointF(5,5));

    // Act
    //tool.onMousePress(press, f.scene);
    item->setSelected(true);
    tool.changeColor(f.scene);
    //tool.onMouseRelease(release, f.scene);

    // Assert
    LineData result = std::get<LineData>(item->getData());
    REQUIRE(result.color == newColor);
}

TEST_CASE("EditTool: changes element width", "[EditTool][Width]") {
    // Arrange
    SceneFixture f;

    DrawableElement element(
        QUuid::createUuid(),
        StrokeData{
            {QPointF(0,0), QPointF(10,10)},
            Qt::black,
            2
        }
        );

    auto* item = DrawableFactory::create(element);
    f.scene->addItem(item);

    EditTool tool;
    qreal newWidth = 8.0;
    tool.setWidth(newWidth);

    // Act
    item->setSelected(true);
    tool.changeColor(f.scene);
    tool.changeWidth(f.scene);


    // Assert
    StrokeData result = std::get<StrokeData>(item->getData());
    REQUIRE(result.thickness == Catch::Approx(newWidth));
}

TEST_CASE("EditTool: no selection does nothing", "[EditTool][Edge]") {
    SceneFixture f;

    DrawableElement element(
        QUuid::createUuid(),
        LineData{{QPointF(0,0), QPointF(10,10)}, Qt::black, 2, {}, {}}
        );
    auto* item = DrawableFactory::create(element);
    f.scene->addItem(item);

    EditTool tool;
    QColor color = Qt::red;
    tool.setColor(color);;
    tool.setWidth(10);

    tool.changeColor(f.scene);
    tool.changeWidth(f.scene);

    auto data = std::get<LineData>(item->getData());
    REQUIRE(data.color == Qt::black);
    REQUIRE(data.thickness == 2);
}

TEST_CASE("EditTool: updates all selected items", "[EditTool][Multi]") {
    SceneFixture f;

    auto* i1 = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        LineData{{QPointF(0,0), QPointF(10,10)}, Qt::black, 2, {}, {}}));
    auto* i2 = DrawableFactory::create(
        DrawableElement(QUuid::createUuid(),
                        StrokeData{{QPointF(0,0)}, Qt::black, 2}));

    f.scene->addItem(i1);
    f.scene->addItem(i2);
    i1->setSelected(true);
    i2->setSelected(true);

    EditTool tool;
    QColor color = Qt::green;
    tool.setColor(color);
    tool.setWidth(6);

    tool.changeColor(f.scene);
    tool.changeWidth(f.scene);

    REQUIRE(std::get<LineData>(i1->getData()).color == Qt::green);
    REQUIRE(std::get<StrokeData>(i2->getData()).thickness == 6);
}
