#include "lexer.h"
#include <vector>
#include <string>
#include "token.h"
#include "string"
#include "stdio.h"
#include"iostream"
lexer::lexer() {
        _tokeni_fiksne_velicine = {{
        {TokenType::SIN, "sin"},
        {TokenType::COS, "cos"},
        {TokenType::TAN, "tan"},
        {TokenType::ARCSIN, "arcsin"},
        {TokenType::ARCCOS, "arccos"},
        {TokenType::ARCTAN, "arctan"},
        {TokenType::LOG, "log"},
        {TokenType::EXP, "exp"},

        {TokenType::X, "x"},
        {TokenType::Y, "y"},

        {TokenType::PLUS, "+"},
        {TokenType::MINUS, "-"},
        {TokenType::PUTA, "*"},
        {TokenType::PODELJENO, "/"},

        {TokenType::LZ, "("},
        {TokenType::DZ, ")"},
        {TokenType::ZAREZ, ","},
        {TokenType::JEDNAKO, "="}
    }};

};

void lexer::spaceMatch(const std::string & trenutna_rec,bool & stillPossible,token &bestMatch)
{
    for(int i = 0 ; i < trenutna_rec.length();i++)
    {
        if(trenutna_rec[i] != ' ')
            return;
    }
    bestMatch = token(TokenType::PRAZNO);
    stillPossible = true;
 }


void lexer::simpleMatch(TokenType t,const std::string rec,const std::string & trenutna_rec,bool & stillPossible,token &bestMatch)
{
    if(rec==trenutna_rec)
    {
        stillPossible = true;
        bestMatch = token(t,0);
    }
    if(rec.compare(0, trenutna_rec.size(), trenutna_rec) == 0)
        stillPossible = true;
}

void lexer::numberMatch(const std::string & trenutna_rec,bool & stillPossible,token &bestMatch)
{

    int imatacku = 0;

    if(!isdigit(trenutna_rec[0]))
        return;

    for(int i = 1 ; i < trenutna_rec.length();i++)
    {
        if(!isdigit(trenutna_rec[i])  && (trenutna_rec[i]!='.'))
            return;

        if(trenutna_rec[i]=='.')
            imatacku +=1;

        if(imatacku > 1)
            return;

    }
    stillPossible = true;

    std::setlocale(LC_ALL, "C");
    std::cout << "\n";
    std::cout<<  std::stof(trenutna_rec) <<std::endl;
    bestMatch = token(TokenType::NUMBER,std::stof(trenutna_rec));
}

std::vector<token> lexer::tokenizeString(const std::string& text)
{
    std::vector<token> tokens;
    std::string trenutna_rec;
    token bestMatch(TokenType::INVALID);

    int parsei = 0;

    while (true) {

        if (parsei >= text.size()) {
            if(trenutna_rec == "" && bestMatch.tip == TokenType::INVALID)
            {

            }else{
                tokens.push_back(token(bestMatch));
            }
            tokens.push_back(token(TokenType::EOI));
            break;
        }

        char c = text[parsei];
        trenutna_rec += c;
        bool stillPossible = false;

        for(int i = 0 ; i < _tokeni_fiksne_velicine.size();i++)
            simpleMatch(_tokeni_fiksne_velicine.at(i).first, _tokeni_fiksne_velicine.at(i).second, trenutna_rec, stillPossible, bestMatch);
        numberMatch(trenutna_rec, stillPossible, bestMatch);
        spaceMatch(trenutna_rec, stillPossible, bestMatch);



        // nije moguce nastaviti string
        if (!stillPossible) {
            if (bestMatch.tip == TokenType::INVALID) {
                tokens.push_back(token(TokenType::INVALID));
                break;
            }

            tokens.push_back(bestMatch);

            // reset nakon pronadjenog stringa
            trenutna_rec = "";
            bestMatch = token(TokenType::INVALID);
            continue;
        }

        parsei++;
    }

    return tokens;
}



std::string tokenTypeToString(TokenType t) {
    switch(t) {
    case TokenType::SIN: return "SIN";
    case TokenType::COS: return "COS";
    case TokenType::TAN: return "TAN";
    case TokenType::ARCSIN: return "ARCSIN";
    case TokenType::ARCCOS: return "ARCCOS";
    case TokenType::ARCTAN: return "ARCTAN";
    case TokenType::LOG: return "LOG";
    case TokenType::EXP: return "EXP";
    case TokenType::X: return "X";
    case TokenType::PLUS: return "PLUS";
    case TokenType::MINUS: return "MINUS";
    case TokenType::PODELJENO: return "PODELJENO";
    case TokenType::PUTA: return "PUTA";
    case TokenType::LZ: return "LZ";
    case TokenType::DZ: return "DZ";
    case TokenType::EOI: return "EOI";
    case TokenType::INVALID: return "INVALID";
    case TokenType::Y: return "Y";
    case TokenType::JEDNAKO: return "JEDNAKO";
    case TokenType::ZAREZ: return "ZAREZ";
    case TokenType::NUMBER: return "BROJ";
    case TokenType::PRAZNO: return "PRAZNO";
    default: return "UNKNOWN";
    }
}

std::string nonTerminalToString(NonTerminal nt)
{
    switch (nt)
    {
    case NonTerminal::S:          return "S";

    case NonTerminal::EQ_PRIME:         return "EQ'";

    case NonTerminal::E:          return "E";
    case NonTerminal::E_PRIME:    return "E'";

    case NonTerminal::T:          return "T";
    case NonTerminal::T_PRIME:    return "T'";

    case NonTerminal::F:          return "F";

    case NonTerminal::FUNC:       return "FUNC";

    default:                      return "UNKNOWN_NONTERMINAL";
    }
}



