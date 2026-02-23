#include "parser.h"

ParseTree::ParseTree() : label(TokenId::NullToken) {
}

ParseTree::ParseTree(TokenId label, ParseTree* left, ParseTree* right) : label(label), left(left), right(right) {
}

ParseTree::ParseTree(double num) : label(TokenId::Num), num(num) {
}

//Is only used by ParseTree::parse
enum class ParseId {
    Operator0, /*Times or  divides*/
    Operator1, /*Plus or minus*/
    OpenParen, /*Open parenthesis*/
    CloseParen, /*Closed parenthesis*/
    Expression /*An expression that can be used as argument for operators*/
};

inline ParseId tokenToParseId(TokenId token) {
    ParseId retVal = ParseId::Expression;
    switch(token)
    {
        case TokenId::NullToken:
            //Should not happen
            retVal = ParseId::Expression;  
            break;
        case TokenId::OpenParen:
            retVal = ParseId::OpenParen;
            break;
        case TokenId::CloseParen:
            retVal = ParseId::CloseParen;
            break;
        case TokenId::Plus:
        case TokenId::Minus:
            retVal = ParseId::Operator1;
            break;
        case TokenId::Prod:
        case TokenId::Div:
            retVal = ParseId::Operator0;
            break;
        case TokenId::Num:
            retVal = ParseId::Expression;
    }
    return retVal;
}

//Reduces stacks; returns whether reduction occured
bool reduceStack(std::vector<ParseTree*>& parseStack, std::vector<ParseId>& idStack, ParseId lookahead) {
    if(idStack.empty()) {
        return false;
    }
    switch(idStack.back())
    {
    case ParseId::Operator0:
    case ParseId::Operator1:
    case ParseId::OpenParen:
        //Can not reduce
        return false;
    case ParseId::CloseParen:
        if(idStack.size() >= 3 && idStack.end()[-2] == ParseId::Expression && idStack.end()[-3] == ParseId::OpenParen) {
            //Close paren
            parseStack.pop_back();
            idStack.pop_back();
            //Open paren
            parseStack.erase(parseStack.end()-2);
            idStack.erase(idStack.end()-2);
            return true;
        } else {
            //Syntax error
        }
    case ParseId::Expression:
        if(idStack.size() >= 3 && idStack.end()[-3] == ParseId::Expression) {
            if(idStack.end()[-2] == ParseId::Operator0
                || (idStack.end()[-2] == ParseId::Operator1 && lookahead != ParseId::Operator0)
            ) {
                parseStack.end()[-2]->setOperator(parseStack.end()[-2]->getLabel(), parseStack.end()[-3], parseStack.back());
                idStack.end()[-2] = ParseId::Expression;

                parseStack.pop_back();
                idStack.pop_back();
                parseStack.erase(parseStack.end()-2);
                idStack.erase(idStack.end()-2);
                return true;
            }
        }
    }
    return false;
}

//Takes a null terminated vector of tokens and an empty vector of ParseTrees to fill with nodes.
//Returns a reference to the result of parsing the tokens; this reference will be an element of nodeContainer.
ParseTree& ParseTree::parse(const std::vector<std::pair<TokenId, std::string::const_iterator> >& tokens, std::vector<ParseTree>& nodeContainer) {
    //Initialize nodes in invalid state
    nodeContainer.clear();
    nodeContainer.reserve(tokens.size());
    std::vector<ParseTree*> parseStack{};
    std::vector<ParseId> idStack{};

    //Main loop over all tokens
    //Indexing +1 is safe since tokens is null terminated
    if(tokens.empty()) {
        return nodeContainer.emplace_back(TokenId::NullToken, nullptr, nullptr);
    }
    for(auto tokenIterator = tokens.begin(); tokenIterator != tokens.end(); ++tokenIterator) {
        //Do reductions
        ParseId lookahead = (tokenIterator == tokens.end()) ? ParseId::CloseParen : tokenToParseId(tokenIterator->first);
        while(reduceStack(parseStack, idStack, lookahead));
        if(tokenIterator->first == TokenId::NullToken) {
            break;
        }

        //Push to stack
        if(tokenIterator->first == TokenId::Num) {
            nodeContainer.emplace_back(std::stod(std::string(tokenIterator->second, (tokenIterator+1)->second)));
        } else{
            nodeContainer.emplace_back(tokenIterator->first, nullptr, nullptr);
        }

        parseStack.push_back(&nodeContainer.back());
        idStack.push_back(tokenToParseId(tokenIterator->first));
    }
    //End of token stream
    if(parseStack.size() == 1 && idStack.front() == ParseId::Expression) {
        return *parseStack.front();
    } else {
        return nodeContainer.emplace_back(TokenId::NullToken, nullptr, nullptr);
    }
}

int ParseTree::setOperator(TokenId label, ParseTree* left, ParseTree* right) {
    this->label = label;
    this->left = left;
    this->right = right;
    return 0;
}

int ParseTree::setNum(double num) {
    this->label = TokenId::Num;
    this->num = num;
    return 0;
}

TokenId ParseTree::getLabel() {
    return label;
}

double ParseTree::getNum() {
    return num;
}

ParseTree* ParseTree::getLeft() {
    return left;
}
ParseTree* ParseTree::getRight() {
    return right;
}