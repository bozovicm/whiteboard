#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "src/controller/tools/Desmos/lexer.h"
#include "src/controller/tools/Desmos/parser.h"
#include "src/controller/tools/Desmos/cvor.h"
#include <catch2/catch_test_macros.hpp>


TEST_CASE("parse_tokens: parses simple expression x+y", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("x+y");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);
    REQUIRE(root->deca.size() > 0);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: parses expression with spaces (spaces removed internally)", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("  x  +  y  ");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);
    REQUIRE(root->deca.size() > 0);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: parses parentheses (x)", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("(x)");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: parses unary minus -x", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("-x");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: parses one-arg function sin(x)", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("sin(x)");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: parses two-arg function log(2,8)", "[Parser][parse_tokens]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("log(2,8)");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::S);
    REQUIRE(root->neTerminal != NonTerminal::PARSE_ERROR);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parse_tokens: returns PARSE_ERROR for invalid syntax x+", "[Parser][parse_tokens][Error]") {
    // Arrange
    lexer lx;
    parser p;
    auto tokens = lx.tokenizeString("x+");

    // Act
    Cvor* root = p.parse_tokens(tokens);

    // Assert
    REQUIRE(root != nullptr);
    REQUIRE(root->neTerminal == NonTerminal::PARSE_ERROR);

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parser::izracunajFunkciju: exp(2,3) = 8", "[Parser][Eval][FUNC]") {
    // Arrange
    lexer lx;
    parser p;

    auto tokens = lx.tokenizeString("exp(2,3)");
    Cvor* root = p.parse_tokens(tokens);

    // Act
    float result = parser::izracunajFunkciju(root);

    // Assert
    REQUIRE(result == Catch::Approx(8.0f));

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parser::izracunajFunkciju: log(2,8) = 3", "[Parser][Eval][FUNC]") {
    // Arrange
    lexer lx;
    parser p;

    auto tokens = lx.tokenizeString("log(2,8)");
    Cvor* root = p.parse_tokens(tokens);

    // Act
    float result = parser::izracunajFunkciju(root);

    // Assert
    REQUIRE(result == Catch::Approx(3.0f));

    // Cleanup
    Cvor::deleteCvorTree(root);
}

TEST_CASE("parser::izracunajFunkciju: sin(0) = 0", "[Parser][Eval][FUNC]") {
    // Arrange
    lexer lx;
    parser p;

    auto tokens = lx.tokenizeString("sin(0)");
    Cvor* root = p.parse_tokens(tokens);

    // Act
    float result = parser::izracunajFunkciju(root);

    // Assert
    REQUIRE(result == Catch::Approx(0.0f));

    // Cleanup
    Cvor::deleteCvorTree(root);
}
