//
// Created by Lande on 15.12.2026.
//

#include "TCalculator.h"

#include "TExpressionNode.h"
#include "TParser.h"
#include "TTokenizer.hpp"

TCalculator::TCalculator(TSymbolTable<TVariable>* symbols) : symbols(symbols) {}

double TCalculator::Evaluate(const std::string& expression) const {
    // Tokenize cleans up after itself if it throws
    TLinkedList<TToken>* tokens = Tokenize(expression);
    TExpressionNode* root = nullptr;

    try {
        TParser parser(tokens, *symbols);
        root = parser.Parse();
        double result = root->Evaluate();

        delete root;
        delete tokens;
        return result;
    } catch (...) {
        // Frees the tokens and the tree before passing the error on
        delete root;
        delete tokens;
        throw;
    }
}
