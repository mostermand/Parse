#include <iostream>
#include <fstream>
#include <string>

#include "lexer.h"
#include "parser.h"

int main(int argc, char** argv){
    std::ifstream expr_file("expression.txt");
    std::string expr(std::istreambuf_iterator<char>(expr_file), {});
    std::vector<std::pair<TokenId, std::string::const_iterator> > tokenList;

    lexString(expr, tokenList);
    
    std::cout<<expr;
}
