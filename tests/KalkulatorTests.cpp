#include <catch2/catch_test_macros.hpp>

#include "src/controller/tools/Desmos/mini_window_kalkulator.h"

#include <QLineEdit>
#include <QPushButton>
#include <QString>
#include <QList>

TEST_CASE("mini_window_kalkulator: display starts empty", "[Kalkulator][Basic]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");

    // Act
    QLineEdit* display = w.findChild<QLineEdit*>();

    // Assert
    REQUIRE(display != nullptr);
    REQUIRE(display->text().isEmpty());
}

TEST_CASE("mini_window_kalkulator: setText sets display text", "[Kalkulator][Basic]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");

    // Act
    w.setText("123");
    QLineEdit* display = w.findChild<QLineEdit*>();

    // Assert
    REQUIRE(display != nullptr);
    REQUIRE(display->text() == "123");
}

TEST_CASE("mini_window_kalkulator: clicking digit appends to display", "[Kalkulator][Digits]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    // Act
    auto buttons = w.findChildren<QPushButton*>();
    QPushButton* b7 = nullptr;
    for (auto* b : buttons) if (b->text() == "7") { b7 = b; break; }
    REQUIRE(b7 != nullptr);

    b7->click();

    // Assert
    REQUIRE(display->text() == "7");
}

TEST_CASE("mini_window_kalkulator: multiple digit clicks build a number", "[Kalkulator][Digits]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    // Act
    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b1=nullptr, *b2=nullptr, *b3=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "1") b1 = b;
        if (b->text() == "2") b2 = b;
        if (b->text() == "3") b3 = b;
    }
    REQUIRE(b1 != nullptr);
    REQUIRE(b2 != nullptr);
    REQUIRE(b3 != nullptr);

    b1->click();
    b2->click();
    b3->click();

    // Assert
    REQUIRE(display->text() == "123");
}

TEST_CASE("mini_window_kalkulator: C clears display", "[Kalkulator][Clear]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);
    display->setText("999");

    // Act
    auto buttons = w.findChildren<QPushButton*>();
    QPushButton* cBtn = nullptr;
    for (auto* b : buttons) if (b->text() == "C") { cBtn = b; break; }
    REQUIRE(cBtn != nullptr);

    cBtn->click();

    // Assert
    REQUIRE(display->text().isEmpty());
}

TEST_CASE("mini_window_kalkulator: pressing operator clears display (ready for second operand)", "[Kalkulator][Ops]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b8=nullptr, *plusBtn=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "8") b8 = b;
        if (b->text() == "+") plusBtn = b;
    }
    REQUIRE(b8 != nullptr);
    REQUIRE(plusBtn != nullptr);

    // Act
    b8->click();
    plusBtn->click();

    // Assert
    REQUIRE(display->text().isEmpty());
}

TEST_CASE("mini_window_kalkulator: 2 + 3 = 5", "[Kalkulator][Ops]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b2=nullptr, *b3=nullptr, *plusBtn=nullptr, *eqBtn=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "2") b2 = b;
        if (b->text() == "3") b3 = b;
        if (b->text() == "+") plusBtn = b;
        if (b->text() == "=") eqBtn = b;
    }
    REQUIRE(b2 != nullptr);
    REQUIRE(b3 != nullptr);
    REQUIRE(plusBtn != nullptr);
    REQUIRE(eqBtn != nullptr);

    // Act
    b2->click();
    plusBtn->click();
    b3->click();
    eqBtn->click();

    // Assert
    REQUIRE(display->text() == "5");
}

TEST_CASE("mini_window_kalkulator: 9 - 4 = 5", "[Kalkulator][Ops]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b9=nullptr, *b4=nullptr, *minusBtn=nullptr, *eqBtn=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "9") b9 = b;
        if (b->text() == "4") b4 = b;
        if (b->text() == "-") minusBtn = b;
        if (b->text() == "=") eqBtn = b;
    }
    REQUIRE(b9 != nullptr);
    REQUIRE(b4 != nullptr);
    REQUIRE(minusBtn != nullptr);
    REQUIRE(eqBtn != nullptr);

    // Act
    b9->click();
    minusBtn->click();
    b4->click();
    eqBtn->click();

    // Assert
    REQUIRE(display->text() == "5");
}

TEST_CASE("mini_window_kalkulator: 6 * 7 = 42", "[Kalkulator][Ops]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b6=nullptr, *b7=nullptr, *mulBtn=nullptr, *eqBtn=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "6") b6 = b;
        if (b->text() == "7") b7 = b;
        if (b->text() == "*") mulBtn = b;
        if (b->text() == "=") eqBtn = b;
    }
    REQUIRE(b6 != nullptr);
    REQUIRE(b7 != nullptr);
    REQUIRE(mulBtn != nullptr);
    REQUIRE(eqBtn != nullptr);

    // Act
    b6->click();
    mulBtn->click();
    b7->click();
    eqBtn->click();

    // Assert
    REQUIRE(display->text() == "42");
}

TEST_CASE("mini_window_kalkulator: 8 / 2 = 4", "[Kalkulator][Ops]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b8=nullptr, *b2=nullptr, *divBtn=nullptr, *eqBtn=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "8") b8 = b;
        if (b->text() == "2") b2 = b;
        if (b->text() == "/") divBtn = b;
        if (b->text() == "=") eqBtn = b;
    }
    REQUIRE(b8 != nullptr);
    REQUIRE(b2 != nullptr);
    REQUIRE(divBtn != nullptr);
    REQUIRE(eqBtn != nullptr);

    // Act
    b8->click();
    divBtn->click();
    b2->click();
    eqBtn->click();

    // Assert
    REQUIRE(display->text() == "4");
}

TEST_CASE("mini_window_kalkulator: C resets state so next operation starts fresh", "[Kalkulator][Clear]") {
    // Arrange
    mini_window_kalkulator w(nullptr, "");
    QLineEdit* display = w.findChild<QLineEdit*>();
    REQUIRE(display != nullptr);

    auto buttons = w.findChildren<QPushButton*>();
    QPushButton *b9=nullptr, *b1=nullptr, *plusBtn=nullptr, *eqBtn=nullptr, *cBtn=nullptr, *b2=nullptr;
    for (auto* b : buttons) {
        if (b->text() == "9") b9 = b;
        if (b->text() == "1") b1 = b;
        if (b->text() == "2") b2 = b;
        if (b->text() == "+") plusBtn = b;
        if (b->text() == "=") eqBtn = b;
        if (b->text() == "C") cBtn = b;
    }
    REQUIRE(b9 != nullptr);
    REQUIRE(b1 != nullptr);
    REQUIRE(b2 != nullptr);
    REQUIRE(plusBtn != nullptr);
    REQUIRE(eqBtn != nullptr);
    REQUIRE(cBtn != nullptr);

    // Act
    // Do 9 + 1 = 10
    b9->click(); plusBtn->click(); b1->click(); eqBtn->click();
    REQUIRE(display->text() == "10");

    // Clear, then do 2 + 2 = 4 (should not continue from 10)
    cBtn->click();
    b2->click(); plusBtn->click(); b2->click(); eqBtn->click();

    // Assert
    REQUIRE(display->text() == "4");
}
