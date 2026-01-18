#ifndef CVOR_H
#define CVOR_H
#include "token.h"
#include "vector"

enum class TIP_CVORA {
    TERMINAL,
    NE_TERMINAL
};

class Cvor{
public:
    TIP_CVORA tip_cvora;

    token Terminal;
    NonTerminal neTerminal;

    std::vector<Cvor*> deca;

    // terminal constructor
    Cvor(token t)
        : tip_cvora(TIP_CVORA::TERMINAL), Terminal(t) {}

    // non-terminal constructor
    Cvor(NonTerminal nt)
        : tip_cvora(TIP_CVORA::NE_TERMINAL),Terminal(TokenType::INVALID), neTerminal(nt) {}
};

#endif // CVOR_H
