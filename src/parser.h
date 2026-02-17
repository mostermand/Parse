#ifndef PARSER_H
#define PARSER_H

#include <memory>

#include "lexer.h"

class ParseTree {
public:
    ParseTree();
    ParseTree(TokenId label, ParseTree* left, ParseTree* right);
    ParseTree(int num);

    static int parse(const std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens);

    int setOperator(TokenId label, ParseTree* left, ParseTree* right);
    int setNum(int num);

    TokenId getLabel();
    int getNum();
private:
    ParseTree* left;
    ParseTree* right;
    TokenId label;
    int num;
};

#endif