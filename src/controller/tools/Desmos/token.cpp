#include "token.h"

token::token(TokenType t,float vred)
{
    vrednost = vred;
    tip = t;
}

std::unordered_set<TokenType> FIRST_F = {
    TokenType::NUMBER,
    TokenType::X,
    TokenType::Y,
    TokenType::LZ,
    TokenType::MINUS,
    TokenType::SIN,
    TokenType::COS,
    TokenType::TAN,
    TokenType::ARCSIN,
    TokenType::ARCCOS,
    TokenType::ARCTAN,
    TokenType::EXP,
    TokenType::LOG
};

std::unordered_set<TokenType> FIRST_T_PRIME = {
    TokenType::PUTA,
    TokenType::PODELJENO
};

std::unordered_set<TokenType> FIRST_T = FIRST_F;

std::unordered_set<TokenType> FIRST_E_PRIME = {
    TokenType::PLUS,
    TokenType::MINUS
};

std::unordered_set<TokenType> FIRST_E = FIRST_F;

std::unordered_set<TokenType> FIRST_EQ_PRIME = {
    TokenType::JEDNAKO
};

std::unordered_set<TokenType> FIRST_S = FIRST_E;

std::unordered_set<TokenType> FIRST_FUNC = {
    TokenType::SIN,
    TokenType::COS,
    TokenType::TAN,
    TokenType::ARCSIN,
    TokenType::ARCCOS,
    TokenType::ARCTAN,
    TokenType::LOG,
    TokenType::EXP
};


std::unordered_set<TokenType> FOLLOW_S = {
    TokenType::EOI
};

std::unordered_set<TokenType> FOLLOW_EQ_PRIME = {
    TokenType::EOI
};

std::unordered_set<TokenType> FOLLOW_E = {
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};

std::unordered_set<TokenType> FOLLOW_E_PRIME = {
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};

std::unordered_set<TokenType> FOLLOW_T = {
    TokenType::PLUS,
    TokenType::MINUS,
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};

std::unordered_set<TokenType> FOLLOW_T_PRIME = {
    TokenType::PLUS,
    TokenType::MINUS,
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};

std::unordered_set<TokenType> FOLLOW_F = {
    TokenType::PUTA,
    TokenType::PODELJENO,
    TokenType::PLUS,
    TokenType::MINUS,
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};

std::unordered_set<TokenType> FOLLOW_FUNC = {
    TokenType::PUTA,
    TokenType::PODELJENO,
    TokenType::PLUS,
    TokenType::MINUS,
    TokenType::JEDNAKO,
    TokenType::EOI,
    TokenType::DZ,
    TokenType::ZAREZ
};



