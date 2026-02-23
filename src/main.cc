#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

#include "lexer.h"
#include "parser.h"

void printIndentation(int indentation) {
    for(int i = 0; i < indentation; ++i) {
        std::cout<<" ";
    }
}
void printParseTree(ParseTree& tree, int indentation = 0) {
    char c = 0;
    printIndentation(indentation);
    switch(tree.getLabel())
    {
    case TokenId::NullToken:
        std::cout<<"Syntax error!\n";
        break;
    case TokenId::OpenParen:
    case TokenId::CloseParen:
        std::cout<<"Error: label is a parenthesis\n";
        break;
    case TokenId::Plus:
        std::cout<<"+\n";
        printParseTree(*tree.getLeft(), indentation+2);
        printParseTree(*tree.getRight(), indentation+2);
        break;
    case TokenId::Minus:
        std::cout<<"-\n";
        printParseTree(*tree.getLeft(), indentation+2);
        printParseTree(*tree.getRight(), indentation+2);
        break;
    case TokenId::Prod:
        std::cout<<"*\n";
        printParseTree(*tree.getLeft(), indentation+2);
        printParseTree(*tree.getRight(), indentation+2);
        break;
    case TokenId::Div:
        std::cout<<"/\n";
        printParseTree(*tree.getLeft(), indentation+2);
        printParseTree(*tree.getRight(), indentation+2);
        break;
    case TokenId::Num:
        std::cout<<tree.getNum()<<"\n";
    }
}

int main(int argc, char** argv){
    std::string expr;
    std::vector<std::pair<TokenId, std::string::const_iterator> > tokenList;
    std::vector<ParseTree> nodes;

    while(true) {
        std::cout<<">";
        std::getline(std::cin, expr);

        lexString(expr, tokenList);
        ParseTree tree = ParseTree::parse(tokenList, nodes);
        printParseTree(tree);

        tokenList.clear();
        nodes.clear();
    }
    
}
