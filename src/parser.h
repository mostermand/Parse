#ifndef PARSER_H
#define PARSER_H

#include <memory>

#include "lexer.h"

class ParseTree {
public:
    ParseTree();
    ParseTree(TokenId label, ParseTree* left, ParseTree* right);
    ParseTree(double num);

    static ParseTree& parse(const std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens, std::vector<ParseTree>& nodeContainer);

    int setOperator(TokenId label, ParseTree* left, ParseTree* right);
    int setNum(double num);

    TokenId getLabel();
    double getNum();
    ParseTree* getLeft();
    ParseTree* getRight();
private:
    ParseTree* left;
    ParseTree* right;
    TokenId label;
    double num;
};

#endif