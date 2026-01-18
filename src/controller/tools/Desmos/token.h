#ifndef TOKEN_H
#define TOKEN_H
#include <string>

enum class TokenType {
    // Functions
    SIN,
    COS,
    TAN,
    ARCSIN,
    ARCCOS,
    ARCTAN,
    LOG,
    EXP,

    // Identifiers / variables
    X,
    Y,
    NUMBER,
    // Operators
    PLUS,
    MINUS,
    PODELJENO,
    PUTA,

    // Parentheses
    LZ,
    DZ,
    ZAREZ,

    // Special
    EOI,
    INVALID,
    JEDNAKO,
    PRAZNO
};

enum class NonTerminal {
    S,          // start symbol

    EQ,
    EQ_PRIME,   // EQ'

    E,
    E_PRIME,    // E'

    T,
    T_PRIME,    // T'

    F
};

class token
{
public:
    TokenType tip;
    token(TokenType tip,float vrednost =0);
};

#endif // TOKEN_H
