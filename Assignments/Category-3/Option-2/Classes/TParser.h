//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TPARSER_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TPARSER_H
#include "TTokenizer.hpp"
#include "TSymbolTable.hpp"
#include "TVariable.h"
#include "TExpressionNode.h"


class TParser {
    public:
    // The parser only reads the token list, the caller still owns it
    TParser(TLinkedList<TToken>* tokens, TSymbolTable<TVariable>& variableTree);

    TExpressionNode* Parse();

private:
    TExpressionNode* ParseExpression();
    TExpressionNode *ParseTerm();
    TExpressionNode *ParsePower();
    TExpressionNode *ParseUnary();
    TExpressionNode *ParsePrimary();

    TToken* Peek() const;   // Token currently being parsed
    void Advance();         // Moves on to the next token

    TNode<TToken>* current; // Which token is currently being parsed?
    TSymbolTable<TVariable>* variableTree;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TPARSER_H
