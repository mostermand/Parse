#include "parser.h"

ParseTree::ParseTree() : label(TokenId::NullToken) {
}

ParseTree::ParseTree(TokenId label, ParseTree* left, ParseTree* right) : label(label), left(left), right(right) {
    if(left == nullptr || right == nullptr) {
        this->label = TokenId::NullToken;
    }
}

ParseTree::ParseTree(int num) : label(TokenId::Num), num(num) {
}

int ParseTree::parse(const std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens) {
    return 0;
}

int ParseTree::setOperator(TokenId label, ParseTree* left, ParseTree* right) {
    this->label = label;
    this->left = left;
    this->right = right;
    return 0;
}

int ParseTree::setNum(int num) {
    this->label = TokenId::Num;
    this->num = num;
    return 0;
}