#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <QSignalSpy>
#include "Page.hpp"
#include "DrawableElement.hpp"
#include "Document.hpp"

static Page* makePage(qint32 index = 0, PageSize size = PageSize::A4(),
                      PageTheme theme = PageTheme::Light())
{
    return new Page(index, size, theme);
}

static DrawableElement makeElement()
{
    QPointF start(0,0);
    QPointF end(1,1);
    return DrawableElement(
        QUuid::createUuid(),
        LineData {
            {start, end},
            Qt::black,
            2.0,
            start,
            end
        });
}

TEST_CASE("Page: adding and retrieving elements", "[Page][Elements]") {
    // Arrange
    Page page(0, PageSize::A4(), PageTheme::Light());
    DrawableElement element = makeElement();
    QUuid id = element.id;

    // Act
    page.addElement(element);
    auto result = page.getElement(id);
    DrawableElement* foundPtr = page.findById(id);

    // Assert
    REQUIRE(page.elements().size() == 1);
    REQUIRE(result.has_value() == true);
    REQUIRE(result->id == id);
    REQUIRE(foundPtr != nullptr);
    REQUIRE(foundPtr->id == id);
}

TEST_CASE("Page: findById returns nullptr if element with given id doesn't exist", "[Page][Elements]") {
    // Arrange
    Page page(0, PageSize::A4(), PageTheme::Light());
    QUuid randomId = QUuid::createUuid();

    // Act
    DrawableElement* foundPtr = page.findById(randomId);

    // Assert
    REQUIRE(foundPtr == nullptr);
}

TEST_CASE("Page: getElement returns null option if element with given id doesn't exist", "[Page][Elements]") {
    // Arrange
    Page* page = makePage();
    QUuid randomId = QUuid::createUuid();

    // Act
    auto result = page->getElement(randomId);

    // Assert
    REQUIRE_FALSE(result.has_value());
}

TEST_CASE("page: getElement returns the correct element if it exists", "[Page][Elements]") {
    // Arrange
    Page* page = makePage();
    DrawableElement element = makeElement();
    page->addElement(element);

    // Act
    auto result = page->getElement(element.id);

    // Assert
    REQUIRE(result.has_value());
    REQUIRE(result.value().id == element.id);
}

TEST_CASE("Page: removeElement removes the element from the page", "[Page][Elements]") {
    // Arrange
    Page page(0, PageSize::A4(), PageTheme::Light());
    DrawableElement element = makeElement();
    page.addElement(element);

    // Act
    page.removeElement(element.id);

    // Assert
    REQUIRE(page.elements().isEmpty());
    REQUIRE(page.getElement(element.id).has_value() == false);
}

TEST_CASE("Page: editElement edits elements data", "[Page][Elements]") {
    // Arrange
    Page page(0, PageSize::A4(), PageTheme::Light());
    DrawableElement element = makeElement();
    page.addElement(element);

    DrawableElement newElement = element;
    LineData newData;
    newData.color = Qt::red;
    newData.thickness = 5.0;
    newElement.data = newData;

    // Act
    page.editElement(element.id, newElement);

    // Assert
    auto updated = page.getElement(element.id);
    REQUIRE(updated.has_value());

    auto updatedData = std::get<LineData>(updated->data);
    REQUIRE(updatedData.color == Qt::red);
    REQUIRE(updatedData.thickness == 5.0);
}
