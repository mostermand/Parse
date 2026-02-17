#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

#include "lexer.h"
#include "parser.h"

int main(int argc, char** argv){
    std::ifstream expr_file("expression.txt");
    std::string expr(std::istreambuf_iterator<char>(expr_file), {});
    std::vector<std::pair<TokenId, std::string::const_iterator> > tokenList;
    std::vector<ParseTree> parseForrest;

    lexString(expr, tokenList);
    int treeCount = std::count_if(tokenList.begin(), tokenList.end(), [](auto token){return token.first != TokenId::OpenParen && token.first != TokenId::CloseParen;});
    parseForrest.reserve(treeCount);
    
}
