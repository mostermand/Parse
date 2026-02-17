#include "lexer.h"

int lexString(const std::string& rawText, std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens) {
    TokenId currentToken = TokenId::NullToken;
    for(auto cit = rawText.begin(); cit != rawText.end(); ++cit) {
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
        case '\t':
        case ' ':
        default:
            return -1; //TODO: error codes
        }
        tokens.push_back(std::make_pair(currentToken, cit));
    }
    tokens.push_back(std::make_pair(TokenId::NullToken, rawText.end()));
    return 0;
}