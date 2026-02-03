#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <QObject>
#include <QSignalSpy>
#include <QUuid>
#include <QDebug>

#include "Document.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"

#include "AddPageResponse.hpp"
#include "EditPageResponse.hpp"
#include "RemovePageResponse.hpp"
#include "AddItemResponse.hpp"
#include "EditItemResponse.hpp"
#include "RemoveItemResponse.hpp"

// Helper utilities ------------------------------------------------------------

static Page* makePage(qint32 index = 0,PageSize size = PageSize::A4(),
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
            2.,
            start,
            end
        });
}

// Test fixture ----------------------------------------------------------------

struct DocumentFixture {
    Document* doc;

    DocumentFixture() {
        Document::destroy();

        doc = Document::instance();

        qRegisterMetaType<AddPageResponse>();
        qRegisterMetaType<RemovePageResponse>();
        qRegisterMetaType<EditPageResponse>();
        qRegisterMetaType<AddItemResponse>();
        qRegisterMetaType<RemoveItemResponse>();
        qRegisterMetaType<EditItemResponse>();
    }
};

// ----------------------------------------------------------------------------
// Singleton
// ----------------------------------------------------------------------------

TEST_CASE("Document is a singleton", "[Document]") {
    // Arrange
    Document* d1 = Document::instance();

    // Act
    Document* d2 = Document::instance();

    // Assert
    REQUIRE(d1 == d2);
}

// ----------------------------------------------------------------------------
// Page management
// ----------------------------------------------------------------------------

TEST_CASE("Document starts empty", "[Document][Pages]") {
    // Arrange
    Document* doc = Document::instance();

    // Act
    qint32 size = doc->size();

    // Assert
    REQUIRE(size == 0);
}

TEST_CASE("addPage increases size and emits AddPageResponse", "[Document][Pages]") {
    // Arrange
    DocumentFixture f;
    QSignalSpy spy(f.doc, &Document::sendAddPageResponse);
    QUuid pendingOpId = QUuid::createUuid();
    Page* page = makePage();

    // Act
    f.doc->addPage(pendingOpId, page);

    // Assert
    REQUIRE(f.doc->size() == 1);
    REQUIRE(spy.count() == 1);

    const AddPageResponse response = spy.takeFirst().at(0).value<AddPageResponse>();

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
}

TEST_CASE("removePage removes page and reindexes remaining pages",
          "[Document][Pages]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage(0));
    f.doc->addPage(QUuid::createUuid(), makePage(1));

    QSignalSpy spy(f.doc, &Document::sendRemovePageResponse);
    QUuid pendingOpId = QUuid::createUuid();

    // Act
    f.doc->removePage(pendingOpId, 0);

    // Assert
    REQUIRE(f.doc->size() == 1);
    REQUIRE(f.doc->getPage(0)->id() == 0);
    REQUIRE(spy.count() == 1);

    const auto response =
        qvariant_cast<RemovePageResponse>(spy.takeFirst().at(0));

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
}

TEST_CASE("editPage updates page size and theme and emits response",
          "[Document][Pages]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());

    QSignalSpy spy(f.doc, &Document::sendEditPageResponse);
    QUuid pendingOpId = QUuid::createUuid();

    // Act
    f.doc->editPage(pendingOpId, 0, PageSize::A4(), PageTheme::Dark());

    // Assert
    REQUIRE(f.doc->getPage(0)->size() == PageSize::A4());
    REQUIRE(f.doc->getPage(0)->theme() == PageTheme::Dark());
    REQUIRE(spy.count() == 1);

    const auto response =
        qvariant_cast<EditPageResponse>(spy.takeFirst().at(0));

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
}

// ----------------------------------------------------------------------------
// Element management
// ----------------------------------------------------------------------------

TEST_CASE("addElement adds element and emits AddItemResponse",
          "[Document][Elements]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());

    DrawableElement element = makeElement();
    QSignalSpy spy(f.doc, &Document::sendAddItemResponse);
    QUuid pendingOpId = QUuid::createUuid();

    // Act
    f.doc->addElement(pendingOpId, 0, element);

    // Assert
    REQUIRE(f.doc->elementExists(0, element.id));
    REQUIRE(spy.count() == 1);

    const auto response =
        qvariant_cast<AddItemResponse>(spy.takeFirst().at(0));

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
    REQUIRE(response.element().id == element.id);
}

TEST_CASE("getElement returns element if it exists",
          "[Document][Elements]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());
    DrawableElement element = makeElement();
    f.doc->addElement(QUuid::createUuid(), 0, element);

    // Act
    auto result = f.doc->getElement(0, element.id);

    // Assert
    REQUIRE(result.has_value());
    REQUIRE(result->id == element.id);
}

TEST_CASE("editElement modifies element and emits EditItemResponse",
          "[Document][Elements]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());

    DrawableElement original = makeElement();
    f.doc->addElement(QUuid::createUuid(), 0, original);

    LineData modifiedData = std::get<LineData>(original.data);
    modifiedData.color = Qt::green;

    QSignalSpy spy(f.doc, &Document::sendEditItemResponse);
    QUuid pendingOpId = QUuid::createUuid();
    DrawableElement modified(
        original.id,
        modifiedData);

    // Act
    f.doc->editElement(pendingOpId, 0, original.id, modified);

    // Assert
    auto result = f.doc->getElement(0, original.id);
    REQUIRE(result.has_value());
    LineData resultData = std::get<LineData>(result->data);
    REQUIRE(resultData.color == modifiedData.color);
    REQUIRE(spy.count() == 1);

    const auto response =
        qvariant_cast<EditItemResponse>(spy.takeFirst().at(0));

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
}

TEST_CASE("removeElement removes element and emits RemoveItemResponse",
          "[Document][Elements]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());

    DrawableElement element = makeElement();
    f.doc->addElement(QUuid::createUuid(), 0, element);

    QSignalSpy spy(f.doc, &Document::sendRemoveItemResponse);
    QUuid pendingOpId = QUuid::createUuid();

    // Act
    f.doc->removeElement(pendingOpId, 0, element.id);

    // Assert
    REQUIRE_FALSE(f.doc->elementExists(0, element.id));
    REQUIRE(spy.count() == 1);

    const auto response =
        qvariant_cast<RemoveItemResponse>(spy.takeFirst().at(0));

    REQUIRE(response.pendingOpId() == pendingOpId);
    REQUIRE(response.pageIdx() == 0);
    REQUIRE(response.valid());
}

// ----------------------------------------------------------------------------
// Existence checks
// ----------------------------------------------------------------------------

TEST_CASE("pageExists returns correct values", "[Document][Existence]") {
    // Arrange
    DocumentFixture f;

    // Act
    bool page0DoesntExist = f.doc->pageExists(0);
    f.doc->addPage(QUuid::createUuid(), makePage());
    bool page0Exists = f.doc->pageExists(0);
    bool page1DoesntExist = f.doc->pageExists(1);

    // Assert
    REQUIRE_FALSE(page0DoesntExist);
    REQUIRE(page0Exists);
    REQUIRE_FALSE(page1DoesntExist);
}

TEST_CASE("elementExists returns correct values", "[Document][Existence]") {
    // Arrange
    DocumentFixture f;
    f.doc->addPage(QUuid::createUuid(), makePage());

    DrawableElement element = makeElement();
    f.doc->addElement(QUuid::createUuid(), 0, element);

    // Act & Assert
    REQUIRE(f.doc->elementExists(0, element.id));
    REQUIRE_FALSE(f.doc->elementExists(0, QUuid::createUuid()));
}
