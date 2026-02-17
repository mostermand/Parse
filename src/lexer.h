#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenId {
    OpenParen,
    CloseParen,
    Plus,
    Minus,
    Prod,
    Div,
    Num,
    NullToken
};

int lexString(const std::string& rawText, std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens);

#endif