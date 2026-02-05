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

    float vrednost;
    // terminal constructor
    Cvor(token t)
        : tip_cvora(TIP_CVORA::TERMINAL), Terminal(t)
    {
        if (t.tip == TokenType::NUMBER)
            vrednost = t.vrednost;
    }

    static void deleteCvorTree(Cvor* root) {
        if (!root) return;  // base case

        for (Cvor* child : root->deca) {
            deleteCvorTree(child);
        }

        root->deca.clear();

        delete root;
    }


    // non-terminal constructor
    Cvor(NonTerminal nt)
        : tip_cvora(TIP_CVORA::NE_TERMINAL),Terminal(TokenType::INVALID), neTerminal(nt) {}
};

#endif // CVOR_H
