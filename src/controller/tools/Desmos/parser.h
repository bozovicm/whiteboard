#ifndef PARSER_H
#define PARSER_H
#include "token.h"
#include "vector"
#include "cvor.h"
class parser
{
public:
    parser();
    Cvor * parse_tokens(std::vector<token> lexer);
    void printTree(Cvor* node, int indent = 0);
    static float izracunajFunkciju(Cvor* node);
    static float x;
    static float y;
    static void set_x_y(float x ,float y);
};
void removePrazno(std::vector<token>& tokens);

#endif // PARSER_H
