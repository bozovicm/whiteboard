#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "src/controller/tools/Desmos/lexer.h"
#include "src/controller/tools/Desmos/token.h"

TEST_CASE("lexer::simpleMatch: exact match sets stillPossible and bestMatch", "[Lexer][simpleMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.simpleMatch(TokenType::SIN, "sin", "sin", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == true);
    REQUIRE(bestMatch.tip == TokenType::SIN);
}

TEST_CASE("lexer::simpleMatch: prefix match sets stillPossible but does not set bestMatch", "[Lexer][simpleMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.simpleMatch(TokenType::SIN, "sin", "s", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == true);
    REQUIRE(bestMatch.tip == TokenType::INVALID); // because not equal, only prefix
}

TEST_CASE("lexer::simpleMatch: non-prefix keeps stillPossible false and bestMatch unchanged", "[Lexer][simpleMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.simpleMatch(TokenType::SIN, "sin", "x", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == false);
    REQUIRE(bestMatch.tip == TokenType::INVALID);
}

TEST_CASE("lexer::spaceMatch: all spaces sets PRAZNO and stillPossible", "[Lexer][spaceMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.spaceMatch("   ", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == true);
    REQUIRE(bestMatch.tip == TokenType::PRAZNO);
}

TEST_CASE("lexer::spaceMatch: mixed spaces and non-space does nothing", "[Lexer][spaceMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.spaceMatch("  x", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == false);
    REQUIRE(bestMatch.tip == TokenType::INVALID);
}

TEST_CASE("lexer::numberMatch: integer sets NUMBER and stillPossible", "[Lexer][numberMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.numberMatch("123", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == true);
    REQUIRE(bestMatch.tip == TokenType::NUMBER);
    REQUIRE(bestMatch.vrednost == Catch::Approx(123.0f));
}

TEST_CASE("lexer::numberMatch: float sets NUMBER and stillPossible", "[Lexer][numberMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.numberMatch("12.5", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == true);
    REQUIRE(bestMatch.tip == TokenType::NUMBER);
    REQUIRE(bestMatch.vrednost == Catch::Approx(12.5f));
}

TEST_CASE("lexer::numberMatch: starts with letter does nothing", "[Lexer][numberMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.numberMatch("x12", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == false);
    REQUIRE(bestMatch.tip == TokenType::INVALID);
}

TEST_CASE("lexer::numberMatch: two dots is invalid and does nothing", "[Lexer][numberMatch]") {
    // Arrange
    lexer lx;
    bool stillPossible = false;
    token bestMatch(TokenType::INVALID);

    // Act
    lx.numberMatch("1.2.3", stillPossible, bestMatch);

    // Assert
    REQUIRE(stillPossible == false);
    REQUIRE(bestMatch.tip == TokenType::INVALID);
}
