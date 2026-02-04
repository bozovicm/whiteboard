#include "parser.h"
#include "cvor.h"
#include "stack"
#include "vector"
#include "iostream"
#include "token.h"
#include "lexer.h"
#include <cmath>
#include <unordered_set>
parser::parser() {}

std::vector<Cvor*> izvedi_Symbol(token lookahead, Cvor* cvoric)
{
    std::vector<Cvor*> vek;
    // S → E EQ'



    switch (cvoric->neTerminal)
    {
    case NonTerminal::S:
        if(FIRST_S.count(lookahead.tip)>0)
        {
            vek.push_back(new Cvor(NonTerminal::E));
            vek.push_back(new Cvor(NonTerminal::EQ_PRIME));
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;

    case NonTerminal::EQ_PRIME:
        if (FIRST_EQ_PRIME.count(lookahead.tip)>0) // '='
        {
            // EQ' → = E
            vek.push_back(new Cvor(token(TokenType::JEDNAKO)));
            vek.push_back(new Cvor(NonTerminal::E));
        }
        else if(FOLLOW_EQ_PRIME.count(lookahead.tip)>0)
        {
            // EQ' → ε
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;


    case NonTerminal::E:
        // E → T E'
        if(FIRST_E.count(lookahead.tip)>0)
        {
            vek.push_back(new Cvor(NonTerminal::T));
            vek.push_back(new Cvor(NonTerminal::E_PRIME));
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;

    case NonTerminal::E_PRIME:
        if (lookahead.tip == TokenType::PLUS)
        {
            // E' → + T E'
            vek.push_back(new Cvor(token(TokenType::PLUS)));
            vek.push_back(new Cvor(NonTerminal::T));
            vek.push_back(new Cvor(NonTerminal::E_PRIME));
        }
        else if (lookahead.tip == TokenType::MINUS)
        {
            // E' → - T E'
            vek.push_back(new Cvor(token(TokenType::MINUS)));
            vek.push_back(new Cvor(NonTerminal::T));
            vek.push_back(new Cvor(NonTerminal::E_PRIME));
        }
        else if (FOLLOW_E_PRIME.count(lookahead.tip)>0)
        {
            // ε
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;

    case NonTerminal::T:
        // T → F T'
        if(FIRST_T.count(lookahead.tip)>0)
        {
            vek.push_back(new Cvor(NonTerminal::F));
            vek.push_back(new Cvor(NonTerminal::T_PRIME));
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;

    case NonTerminal::T_PRIME:
        if (lookahead.tip == TokenType::PUTA)
        {
            // T' → * F T'
            vek.push_back(new Cvor(token(TokenType::PUTA)));
            vek.push_back(new Cvor(NonTerminal::F));
            vek.push_back(new Cvor(NonTerminal::T_PRIME));
        }
        else if (lookahead.tip == TokenType::PODELJENO)
        {
            // T' → / F T'
            vek.push_back(new Cvor(token(TokenType::PODELJENO)));
            vek.push_back(new Cvor(NonTerminal::F));
            vek.push_back(new Cvor(NonTerminal::T_PRIME));
        }
        else if (FOLLOW_T_PRIME.count(lookahead.tip)>0)
        {
            // ε
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;
    case NonTerminal::PARSE_ERROR:
        return { new Cvor(NonTerminal::PARSE_ERROR) };

    case NonTerminal::F:
        if (lookahead.tip == TokenType::NUMBER)
        {
            vek.push_back(new Cvor(token(TokenType::NUMBER)));
        }
        else if (lookahead.tip == TokenType::X)
        {
            vek.push_back(new Cvor(token(TokenType::X)));
        }
        else if (lookahead.tip == TokenType::Y)
        {
            vek.push_back(new Cvor(token(TokenType::Y)));
        }
        else if (lookahead.tip == TokenType::LZ)
        {
            vek.push_back(new Cvor(token(TokenType::LZ)));
            vek.push_back(new Cvor(NonTerminal::E));
            vek.push_back(new Cvor(token(TokenType::DZ)));
        }
        else if (lookahead.tip == TokenType::MINUS)
        {
            // F → - F   (unary minus)
            vek.push_back(new Cvor(token(TokenType::MINUS)));
            vek.push_back(new Cvor(NonTerminal::F));
        }
        else if (FIRST_FUNC.count(lookahead.tip)>0)
        {
            // F → FUNC
            vek.push_back(new Cvor(NonTerminal::FUNC));
        }else{
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;

    case NonTerminal::FUNC:
        if (lookahead.tip == TokenType::SIN ||
            lookahead.tip == TokenType::COS ||
            lookahead.tip == TokenType::TAN ||
            lookahead.tip == TokenType::ARCSIN ||
            lookahead.tip == TokenType::ARCCOS ||
            lookahead.tip == TokenType::ARCTAN)
        {
            // FUNC → f ( E )
            vek.push_back(new Cvor(token(lookahead.tip)));
            vek.push_back(new Cvor(token(TokenType::LZ)));
            vek.push_back(new Cvor(NonTerminal::E));
            vek.push_back(new Cvor(token(TokenType::DZ)));
        }
        else if (lookahead.tip == TokenType::EXP ||
                 lookahead.tip == TokenType::LOG)
        {
            // FUNC → f ( E , E )
            vek.push_back(new Cvor(token(lookahead.tip)));
            vek.push_back(new Cvor(token(TokenType::LZ)));
            vek.push_back(new Cvor(NonTerminal::E));
            vek.push_back(new Cvor(token(TokenType::ZAREZ)));
            vek.push_back(new Cvor(NonTerminal::E));
            vek.push_back(new Cvor(token(TokenType::DZ)));
        }
        else
        {
            return { new Cvor(NonTerminal::PARSE_ERROR) };
        }
        break;
    }

    return vek;
}


void parser::set_x_y(float x_set ,float y_set)
{
    parser::x = x_set;
    parser::y = y_set;
}
float parser::x = 0.0f;
float parser::y = 0.0f;

float parser::izracunajFunkciju(Cvor* node)
{
    float vrednostSaOvogNivoa = 0;
    std::vector<Cvor*> decica = node->deca;

    if(node->neTerminal == NonTerminal::FUNC && node->tip_cvora == TIP_CVORA::NE_TERMINAL) //terminal
    {
        if(decica.at(0)->Terminal.tip == TokenType::SIN)
            return std::sin(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::COS)
            return std::cos(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::TAN)
            return std::tan(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::ARCSIN)
            return std::asin(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::ARCCOS)
            return std::acos(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::ARCTAN)
            return std::atan(izracunajFunkciju(decica.at(2)));

        if(decica.at(0)->Terminal.tip == TokenType::EXP)
            return std::pow(izracunajFunkciju(decica.at(2)),izracunajFunkciju(decica.at(4)));

        if(decica.at(0)->Terminal.tip == TokenType::LOG)
            return std::log(izracunajFunkciju(decica.at(4)))/std::log(izracunajFunkciju(decica.at(2)));

    }

    if(node->neTerminal == NonTerminal::F && node->tip_cvora == TIP_CVORA::NE_TERMINAL)
    {
        if(decica.at(0)->Terminal.tip == TokenType::NUMBER && decica.at(0)->tip_cvora == TIP_CVORA::TERMINAL)
        {
            return decica.at(0)->Terminal.vrednost;
        }

        if(decica.at(0)->Terminal.tip == TokenType::X && decica.at(0)->tip_cvora == TIP_CVORA::TERMINAL)
            return parser::x;

        if(decica.at(0)->Terminal.tip == TokenType::Y && decica.at(0)->tip_cvora == TIP_CVORA::TERMINAL)
            return parser::y;

        if(decica.at(0)->neTerminal == NonTerminal::FUNC  && decica.at(0)->tip_cvora == TIP_CVORA::NE_TERMINAL)
            return izracunajFunkciju(node->deca.at(0));

        if(decica.size() == 3)
            if(decica.at(1)->neTerminal == NonTerminal::E)
                return izracunajFunkciju(node->deca.at(1));

        if(decica.size() == 2)
            if(decica.at(1)->neTerminal == NonTerminal::F)
                return -izracunajFunkciju(node->deca.at(1));
    }

        if(node->neTerminal == NonTerminal::S)
            return izracunajFunkciju(decica.at(0)) - izracunajFunkciju(decica.at(1));

        if(node->neTerminal == NonTerminal::EQ_PRIME && node->deca.size() == 2)
            return izracunajFunkciju(decica.at(1));

        if(node->neTerminal == NonTerminal::EQ_PRIME && node->deca.size() == 0)
            return 0;

        if(node->neTerminal == NonTerminal::E)
            return izracunajFunkciju(decica.at(0)) + izracunajFunkciju(decica.at(1));

        if(node->neTerminal == NonTerminal::E_PRIME)
        {
            if(decica.size() == 3)
            {
                if(decica.at(0)->Terminal.tip==TokenType::PLUS)
                    return  izracunajFunkciju(decica.at(1)) + izracunajFunkciju(decica.at(2));

                if(node->neTerminal == NonTerminal::E_PRIME && decica.at(0)->Terminal.tip==TokenType::MINUS)
                    return  -izracunajFunkciju(decica.at(1)) + izracunajFunkciju(decica.at(2));
            }else{
                return 0;
            }
        }


        if(node->neTerminal == NonTerminal::T)
            return  izracunajFunkciju(decica.at(0)) * izracunajFunkciju(decica.at(1));



        if(node->neTerminal == NonTerminal::T_PRIME)
        {
            if(decica.size() ==3)
            {

                if( node->deca.at(0)->Terminal.tip == TokenType::PUTA)
                    return  izracunajFunkciju(decica.at(1)) * izracunajFunkciju(decica.at(2));


                if( node->deca.at(0)->Terminal.tip == TokenType::PODELJENO)
                    return  1/izracunajFunkciju(decica.at(1)) * izracunajFunkciju(decica.at(2));
            }else{
                return 1;
            }
        }


        printf("izracunavanje error ");
        return 0;

}



void parser::printTree(Cvor* node, int indent) {
    if (!node) return; // ako je null

    // Print indentation
    for (int i = 0; i < indent; ++i) std::cout << "  ";

    // Print node info
    if (node->tip_cvora == TIP_CVORA::TERMINAL)
        std::cout << "Terminal: " << tokenTypeToString(node->Terminal.tip);
    else
        std::cout << "NonTerminal: " << nonTerminalToString(node->neTerminal);

    std::cout << std::endl;

    // Recurse for children
    for (auto child : node->deca) {
        printTree(child, indent + 1);
    }
}

void removePrazno(std::vector<token>& tokens) {
    std::vector<token> temp;
    for (const auto& t : tokens) {
        if (t.tip != TokenType::PRAZNO) {
            temp.push_back(t);
        }
    }
    tokens = temp;
}

Cvor * parser::parse_tokens(std::vector<token> nizTokenaSaUlaza)
{
    removePrazno(nizTokenaSaUlaza); // otklanja prazno iz gramatike :)
    Cvor * startSymbol = new Cvor(NonTerminal::S);
    Cvor * endofinput_Symbol =new  Cvor(token(TokenType::EOI));
    std::stack<Cvor*> izveden_String;
    izveden_String.push(endofinput_Symbol);
    izveden_String.push(startSymbol);
    int parseSymbolIndex = 0;
    while(true)
    {
        // AKO JE EOI ZAUSTAVLJA PRAVLJENJE TREE
        if (izveden_String.top()->tip_cvora == TIP_CVORA::TERMINAL &&
            izveden_String.top()->Terminal.tip == TokenType::EOI &&
            nizTokenaSaUlaza[parseSymbolIndex].tip == TokenType::EOI)
        {
            izveden_String.pop();
            break;
        }

        if(izveden_String.top()->tip_cvora ==TIP_CVORA::TERMINAL)
        {
            if(nizTokenaSaUlaza.at(parseSymbolIndex).tip == izveden_String.top()->Terminal.tip)
            {
                // AKO JE PREPOZNAT TOKEN TERMINAL SKLANJAMO GA
                if(izveden_String.top()->Terminal.tip == TokenType::NUMBER)
                {
                    printf("nadjen number %f ",nizTokenaSaUlaza.at(parseSymbolIndex).vrednost);
                    izveden_String.top()->Terminal.vrednost = nizTokenaSaUlaza.at(parseSymbolIndex).vrednost  ;
                }
                parseSymbolIndex++;
                izveden_String.pop();
            }else{
                // TERMINAL JE ALI NIJE GA MOGUCE IZVESTI GA
                return new Cvor(NonTerminal::PARSE_ERROR);
                break;
            }
        }else if (izveden_String.top()->tip_cvora ==TIP_CVORA::NE_TERMINAL){
            //izvedi_Symbol VRACA ADEKVATAN SIMBOL KOJI BI NASTAVIO IZVODJENJE NA OSNOVU PREDUVIDA
            std::vector<Cvor*> noviSimbolizaDodavanje = izvedi_Symbol(nizTokenaSaUlaza[parseSymbolIndex],izveden_String.top());
            if(noviSimbolizaDodavanje.size()==1)
                if(noviSimbolizaDodavanje.at(0)->neTerminal == NonTerminal::PARSE_ERROR)
                    return new Cvor(NonTerminal::PARSE_ERROR);


            // DODAJEMO DECU
            for(int i = 0 ; i < noviSimbolizaDodavanje.size();i++)
                izveden_String.top()->deca.push_back(noviSimbolizaDodavanje.at(i));

            izveden_String.pop();
            for (int i = (int)noviSimbolizaDodavanje.size() - 1; i >= 0; --i)
                izveden_String.push(noviSimbolizaDodavanje.at(i));
            //printf("%d\n",izveden_String.size());
        }

    }


    return startSymbol;

}
