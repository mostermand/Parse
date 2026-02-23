#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenId {
    NullToken,
    OpenParen,
    CloseParen,
    Plus,
    Minus,
    Prod,
    Div,
    Num
};

int lexString(const std::string& rawText, std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens);

#endif