#include <catch2/catch_test_macros.hpp>

#include "src/controller/tools/Desmos/lexer.h"
#include "src/controller/tools/Desmos/token.h"
#include <catch2/catch_approx.hpp>

TEST_CASE("Lexer: x+y produces X PLUS Y EOI", "[Lexer][Basic]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("x+y");

    // Assert
    REQUIRE(tokens.size() == 4);
    REQUIRE(tokens[0].tip == TokenType::X);
    REQUIRE(tokens[1].tip == TokenType::PLUS);
    REQUIRE(tokens[2].tip == TokenType::Y);
    REQUIRE(tokens[3].tip == TokenType::EOI);
}

TEST_CASE("Lexer: sin(x) produces SIN ( X ) EOI", "[Lexer][Function]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("sin(x)");

    // Assert
    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens[0].tip == TokenType::SIN);
    REQUIRE(tokens[1].tip == TokenType::LZ);
    REQUIRE(tokens[2].tip == TokenType::X);
    REQUIRE(tokens[3].tip == TokenType::DZ);
    REQUIRE(tokens[4].tip == TokenType::EOI);
}

TEST_CASE("Lexer: arcsin(x) is not tokenized as sin(x)", "[Lexer][Function]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("arcsin(x)");

    // Assert
    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens[0].tip == TokenType::ARCSIN);
    REQUIRE(tokens[1].tip == TokenType::LZ);
    REQUIRE(tokens[2].tip == TokenType::X);
    REQUIRE(tokens[3].tip == TokenType::DZ);
    REQUIRE(tokens[4].tip == TokenType::EOI);
}

TEST_CASE("Lexer: integer number token", "[Lexer][Number]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("123");

    // Assert
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens[0].tip == TokenType::NUMBER);
    REQUIRE(tokens[0].vrednost == Catch::Approx(123.0f));
    REQUIRE(tokens[1].tip == TokenType::EOI);
}

TEST_CASE("Lexer: floating point number token", "[Lexer][Number]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("12.5");

    // Assert
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens[0].tip == TokenType::NUMBER);
    REQUIRE(tokens[0].vrednost == Catch::Approx(12.5f));
    REQUIRE(tokens[1].tip == TokenType::EOI);
}

TEST_CASE("Lexer: invalid number produces INVALID token", "[Lexer][Invalid]") {
    // Arrange
    lexer lx;

    // Act
    auto tokens = lx.tokenizeString("1.2.3");

    // Assert
    REQUIRE(tokens.size() >= 2);
    REQUIRE(tokens[0].tip == TokenType::NUMBER);
    REQUIRE(tokens[1].tip == TokenType::INVALID);
}
