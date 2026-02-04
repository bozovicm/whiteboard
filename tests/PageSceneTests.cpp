#include <catch2/catch_test_macros.hpp>
#include "PageScene.hpp"
#include "View.hpp"
#include "StrokeItem.hpp"

static StrokeItem* createItem() {
    return new StrokeItem(QUuid::createUuid(), StrokeData {
        {QPointF(0,0)}, Qt::black, 2.});
}

static DrawableElement createElement(QUuid id = QUuid::createUuid())
{
    QPointF start(0,0);
    QPointF end(1,1);
    return DrawableElement(
        id,
        LineData {
            {start, end},
            Qt::black,
            2.,
            start,
            end
        });
}

TEST_CASE("PageScene: addItem adds item to scene and to hash map", "[PageScene][addItem]") {
    // Arrange
    PageScene* scene = new PageScene(nullptr);

    // Act
    StrokeItem* item = new StrokeItem(QUuid::createUuid(), StrokeData {
        {QPointF(0,0)}, Qt::black, 2.
    });
    scene->addItem(item);
    auto it = scene->itemsHash().find(item->elementId());
    auto itemFound = it != scene->itemsHash().end();

    // // Assert
    REQUIRE(item->scene() != nullptr);
    REQUIRE(itemFound);

    delete scene;
}

TEST_CASE("PageScene: itemExists returns correct values", "[PageScene][itemExists]") {
    // Arrange
    PageScene* scene = new PageScene(nullptr);
    auto* item = createItem();
    scene->addItem(item);

    // Act
    auto itemExists = scene->itemExists(item->elementId());
    auto itemDoesntExist = scene->itemExists(QUuid::createUuid());

    // Assert
    REQUIRE(itemExists);
    REQUIRE_FALSE(itemDoesntExist);
}

TEST_CASE("PageScene: removeItem removes item from scene and hash map", "[PageScene][removeItem]") {
    // Arrange
    PageScene* scene= new PageScene(nullptr);
    auto* item = createItem();
    scene->addItem(item);

    // Act
    scene->removeItem(item);
    auto it = scene->itemsHash().find(item->elementId());
    auto itemFound = it != scene->itemsHash().end();

    // Assert
    REQUIRE(item->scene() == nullptr);
    REQUIRE_FALSE(itemFound);
}

TEST_CASE("PageScene: receiveXResponse resolves responses when pageIdx matches that don't exist in the operation manager", "[PageScene][ReceiveResponse]") {
    // Arrange
    PageScene* scene = new PageScene(nullptr);
    scene->pageIdx(1);
    auto element = createElement();
    AddItemResponse response(QUuid::createUuid(), 1, true, element);

    // Act
    scene->receiveAddItemResponse(response);
    auto itemExists = scene->itemExists(element.id);

    // Assert
    REQUIRE(itemExists);
}

TEST_CASE("PageScene: receiveXResponse ignores responses when pageIdx mismatches", "[PageScene][ReceiveResponse]") {
    // Arrange
    PageScene* scene = new PageScene(nullptr);
    scene->pageIdx(1);
    auto element = createElement();
    AddItemResponse response(QUuid::createUuid(), 0, true, element);

    // Act
    scene->receiveAddItemResponse(response);
    auto itemExists = scene->itemExists(element.id);

    // Assert
    REQUIRE_FALSE(itemExists);
}
