#include "lexer.h"

int lexString(const std::string& rawText, std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens) {
    TokenId currentToken = TokenId::NullToken;
    auto cit = rawText.begin();
    while(cit != rawText.end()) {
        switch(*cit)
        {
        case '(':
            currentToken = TokenId::OpenParen;
            break;
        case ')':
            currentToken = TokenId::CloseParen;
            break;
        case '+':
            currentToken = TokenId::Plus;
            break;
        case '-':
            currentToken = TokenId::Minus;
            break;
        case '*':
            currentToken = TokenId::Prod;
            break;
        case '/':
            currentToken = TokenId::Div;
            break;
        //ignore whitespace
        case '\n':
        case '\t':
        case ' ':
            currentToken = TokenId::NullToken;
            break;
        default:
            //ASCII 0 to 9 are 0x30 to 0x39
            if(*cit - 0x30 < 10 && *cit - 0x30 >= 0) {
                currentToken = TokenId::Num;
            } else {
                return -1; //TODO: error codes
            }
        }
        if(currentToken != TokenId::NullToken) {
            tokens.push_back(std::make_pair(currentToken, cit));
        }
        ++cit;
        while(cit != rawText.end() && (*cit - 0x30 < 10 && *cit - 0x30 >= 0) && currentToken == TokenId::Num) {
            ++cit;
        }
    }
    tokens.push_back(std::make_pair(TokenId::NullToken, rawText.end()));
    return 0;
}