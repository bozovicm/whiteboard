#ifndef TOKEN_H
#define TOKEN_H
#include <string>
#include "unordered_set"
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

    EQ_PRIME,         // = E | ε

    E,
    E_PRIME,    // E'

    T,
    T_PRIME,    // T'

    F,
    FUNC,
    PARSE_ERROR
};


extern std::unordered_set<TokenType> FIRST_F;
extern std::unordered_set<TokenType> FIRST_T_PRIME;
extern std::unordered_set<TokenType> FIRST_T;
extern std::unordered_set<TokenType> FIRST_E_PRIME;
extern std::unordered_set<TokenType> FIRST_E;
extern std::unordered_set<TokenType> FIRST_EQ_PRIME;
extern std::unordered_set<TokenType> FIRST_S;
extern std::unordered_set<TokenType> FIRST_FUNC;

// FOLLOW sets
extern std::unordered_set<TokenType> FOLLOW_S;
extern std::unordered_set<TokenType> FOLLOW_EQ_PRIME;
extern std::unordered_set<TokenType> FOLLOW_E;
extern std::unordered_set<TokenType> FOLLOW_E_PRIME;
extern std::unordered_set<TokenType> FOLLOW_T;
extern std::unordered_set<TokenType> FOLLOW_T_PRIME;
extern std::unordered_set<TokenType> FOLLOW_F;
extern std::unordered_set<TokenType> FOLLOW_FUNC;


class token
{
public:
    TokenType tip;
    float vrednost;
    token(TokenType tip,float vrednost =0);
};

#endif // TOKEN_H
