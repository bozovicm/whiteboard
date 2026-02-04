#include <catch2/catch_test_macros.hpp>

#include "PageScene.hpp"
#include "View.hpp"
#include "UiManager.hpp"
#include "Document.hpp"

static PageScene* createPage(QWidget* parent = nullptr,
    qint32 idx = 0, PageSize size = PageSize::A4(), PageTheme theme = PageTheme::EasyReader()) {
    return new PageScene(size, theme, idx, parent);
}

TEST_CASE("View: view has one scene after initialization", "[View][Initialization]") {
    // Arrange
    View* v = new View(nullptr);

    // Act & Assert
    v->initialize();
    auto* scene = v->currentPageScene();
    auto sceneNotNullptr = scene != nullptr;
    REQUIRE(sceneNotNullptr);

    auto expectedPageIdx = 0;
    auto realPageIdx = scene->pageIdx();
    REQUIRE(realPageIdx == expectedPageIdx);
    REQUIRE(v->pages().size() == 1);

    delete v;
}

TEST_CASE("View: addPage adds a new page", "[View][addPage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* scene = createPage(v, 1);

    // Act
    v->addPage(scene);
    auto noOfPages = v->pages().size();
    auto expectedPageSize = 2;

    // Assert
    REQUIRE(noOfPages == expectedPageSize);
    delete v;
}

TEST_CASE("View: pageExists returns correct values", "[View][pageExists]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();

    // Act
    auto pageExists = v->pageExists(0);
    auto pageDoesntExist = v->pageExists(1);

    // Assert
    REQUIRE(pageExists);
    REQUIRE_FALSE(pageDoesntExist);
}

TEST_CASE("View: setCurrentPage sets the current page when it exists", "[View][setCurrentPage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page = createPage(v, 1);
    v->addPage(page);

    // Act
    v->setCurrentPage(1);
    auto currentPageIdx = v->currentPageIdx();
    auto expectedPageIdx = 1;

    // Assert
    REQUIRE(currentPageIdx == expectedPageIdx);
    delete v;
}

TEST_CASE("View: setCurrentPage does nothing when the page doesn't exist", "[View][setCurrentPage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();

    // Act
    v->setCurrentPage(1);
    auto currentPageIdx = v->currentPageIdx();
    auto expectedPageIdx = 0;

    // Assert
    REQUIRE(currentPageIdx == expectedPageIdx);
    delete v;
}

TEST_CASE("View: addPage reindexes pages", "[View][addPage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page1 = createPage(v, 1);
    PageScene* page2 = createPage(v, 1);
    v->addPage(page1);
    v->setCurrentPage(1);

    // Act
    v->addPage(page2);
    auto page1RealIndex = page1->pageIdx();
    auto page1ExpectedIndex = 2;

    auto page2RealIndex = page2->pageIdx();
    auto page2ExpectedIndex = 1;

    // Assert
    CHECK(page1RealIndex == page1ExpectedIndex);
    REQUIRE(page2RealIndex == page2ExpectedIndex);
    delete v;
}

TEST_CASE("View: removePage removes page", "[View][removePage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page = createPage(v, 1);
    v->addPage(page);

    // Act
    v->removePage(page->pageIdx());
    auto pageExists = v->pageExists(1);
    auto noOfPages = v->pages().size();
    auto expectedNoOfPages = 1;

    // Assert
    REQUIRE_FALSE(pageExists);
    REQUIRE(noOfPages == expectedNoOfPages);
    delete v;
}

TEST_CASE("View: removePage reindexes pages", "[View][addPage]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page1 = createPage(v, 1);
    PageScene* page2 = createPage(v, 2);
    v->addPage(page1);
    v->addPage(page2);
    v->setCurrentPage(1);

    // Act
    v->removePage(1);
    auto page2RealIndex = page2->pageIdx();
    auto page2ExpectedIndex = 1;

    // Assert
    REQUIRE(page2RealIndex == page2ExpectedIndex);
    delete v;
}

TEST_CASE("View: nextPage advances to next page when it exists", "[View][PageNavigation]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page = createPage(v, 1);
    v->addPage(page);
    v->setCurrentPage(0);

    // Act
    v->nextPage();
    auto expectedCurrentPage = 1;
    auto realCurrentPage = v->currentPageIdx();

    // Assert
    REQUIRE(realCurrentPage == expectedCurrentPage);
    delete v;
}

TEST_CASE("View: nextPage does nothing when it doesn't exist", "[View][PageNavigation]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    v->setCurrentPage(0);

    // Act
    v->nextPage();
    auto expectedCurrentPage = 0;
    auto realCurrentPage = v->currentPageIdx();

    // Assert
    REQUIRE(realCurrentPage == expectedCurrentPage);
    delete v;
}

TEST_CASE("View: previousPage advances to next page when it exists", "[View][PageNavigation]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    PageScene* page = createPage(v, 1);
    v->addPage(page);
    v->setCurrentPage(1);

    // Act
    v->previousPage();
    auto expectedCurrentPage = 0;
    auto realCurrentPage = v->currentPageIdx();

    // Assert
    REQUIRE(realCurrentPage == expectedCurrentPage);
    delete v;
}

TEST_CASE("View: prevPage does nothing when it doesn't exist", "[View][PageNavigation]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    v->setCurrentPage(0);

    // Act
    v->previousPage();
    auto expectedCurrentPage = 0;
    auto realCurrentPage = v->currentPageIdx();

    // Assert
    REQUIRE(realCurrentPage == expectedCurrentPage);
    delete v;
}

TEST_CASE("View: editPageSize edits the size of the page", "[View][editPageSize]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    auto expectedPageSize = v->currentPageScene()->size().name;

    // Act
    v->editPageSize(PageSize::A5());
    auto realPageSize = v->currentPageScene()->size().name;

    // Assert
    REQUIRE_FALSE(expectedPageSize == realPageSize);
}

TEST_CASE("View: editPageTheme edits the theme of the page", "[View][editPageTheme]") {
    // Arrange
    View* v = new View(nullptr);
    v->initialize();
    auto expectedPageTheme = v->currentPageScene()->theme().name;

    // Act
    v->editPageTheme(PageTheme::Dark());
    auto realPageTheme= v->currentPageScene()->theme().name;

    // Assert
    REQUIRE(expectedPageTheme != realPageTheme);
}
