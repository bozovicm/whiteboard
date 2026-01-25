#ifndef LEXER_H
#define LEXER_H
#include <vector>
#include <string>
#include "token.h"
#include "string"
class lexer
{
public:
    lexer();
    std::vector<token> tokenizeString(const std::string& text);
    std::vector<std::pair<TokenType, std::string>> _tokeni_fiksne_velicine;
    void simpleMatch(TokenType t,const std::string rec,const std::string & trenutna_rec,bool & stillPossible,token &bestMatch);
    void numberMatch(const std::string & trenutna_rec,bool & stillPossible,token &bestMatch);
    void spaceMatch(const std::string & trenutna_rec,bool & stillPossible,token &bestMatch);

};

std::string tokenTypeToString(TokenType t);
std::string nonTerminalToString(NonTerminal nt);


#endif // LEXER_H
