//
//
// Created by Lande on 15.12.2026.
//

#include "TParser.h"
#include <stdexcept>

TParser::TParser(TLinkedList<TToken>* tokens, TSymbolTable<TVariable>& variableTree)
    : current(tokens->GetHead()->GetNext()), variableTree(&variableTree) {}

TToken* TParser::Peek() const {
    return current->GetData();
}

// Never moves past the End token, since ParsePrimary stops there
void TParser::Advance() {
    current = current->GetNext();
}

TExpressionNode* TParser::Parse() {
    TExpressionNode* root = ParseExpression();

    // Everything must be used up
    if (Peek()->type != ETokenType::End) {
        delete root;
        throw std::runtime_error("Unexpected '" + Peek()->text + "'");
    }
    return root;
}

// Parses expressions (+, -)
TExpressionNode* TParser::ParseExpression() {
    TExpressionNode* left = ParseTerm();

    while (Peek()->type == ETokenType::Operator &&
           (Peek()->text == "+" || Peek()->text == "-")) {
        std::string operation = Peek()->text;   // read the operator first
        Advance();                                        // then move past it

        TExpressionNode* right;
        try {
            right = ParseTerm();
        } catch (...) {
            delete left;   // free what was built so far
            throw;         // pass the same error on
        }
        left = new TExpressionNode(EExpressionType::Operator, operation, left, right);
    }
    return left;
}

// Parses terms (*, /)
TExpressionNode* TParser::ParseTerm() {
    TExpressionNode* left = ParseUnary();

    while (Peek()->type == ETokenType::Operator &&
           (Peek()->text == "*" || Peek()->text == "/")) {
        std::string operation = Peek()->text;
        Advance();

        TExpressionNode* right;
        try {
            right = ParseUnary();
        } catch (...) {
            delete left;   // free what was built so far
            throw;         // pass the same error on
        }
        left = new TExpressionNode(EExpressionType::Operator, operation, left, right);
    }
    return left;
}

// Parses powers (^), binds tighter than unary minus so -3^2 = -(3^2)
TExpressionNode* TParser::ParsePower() {
    TExpressionNode* base = ParsePrimary();

    if (Peek()->type == ETokenType::Operator && Peek()->text == "^") {
        Advance();
        TExpressionNode* exponent;
        try {
            exponent = ParseUnary(); // Allows 2^-1, and 2^3^2 stays right-associative
        } catch (...) {
            delete base;        // free what was built so far
            throw;              // pass the same error on
        }

        return new TExpressionNode(EExpressionType::Operator, "^", base, exponent);
    }
    return base;
}

// Parses negative values
// -x -> 0 - x
TExpressionNode* TParser::ParseUnary() {
    if (Peek()->type == ETokenType::Operator && Peek()->text == "-") {
        Advance();
        TExpressionNode* node = ParseUnary();

        return new TExpressionNode(EExpressionType::Operator, "-", new TExpressionNode(0.0), node);
    }
    return ParsePower();
}

TExpressionNode* TParser::ParsePrimary() {
    TToken token = *Peek();

    // Stop here so the parser never moves past END
    if (token.type == ETokenType::End) {
        throw std::runtime_error("The expression ended too early");
    }
    Advance();

    switch (token.type) {
        case ETokenType::Number:
            return new TExpressionNode(token.value);

        case ETokenType::Variable: {
            TVariable* variable = variableTree->Search(token.text);
            if (variable == nullptr) {
                throw std::runtime_error("Variable not found: " + token.text);
            }
            return new TExpressionNode(variable->GetValue());
        }

        case ETokenType::Function: {
            if (Peek()->type != ETokenType::LeftParenthesis) {
                throw std::runtime_error("Expected '(' after: " + token.text);
            }
            Advance();

            TExpressionNode* node = ParseExpression();

            if (Peek()->type != ETokenType::RightParenthesis) {
                delete node;
                throw std::runtime_error("Expected ')' after: " + token.text);
            }
            Advance();

            return new TExpressionNode(EExpressionType::Function, token.text, node);
        }

        case ETokenType::LeftParenthesis: {
            TExpressionNode* node = ParseExpression();

            if (Peek()->type != ETokenType::RightParenthesis) {
                delete node;
                throw std::runtime_error("Expected ')'");
            }
            Advance();

            return node;
        }

        default:
            throw std::runtime_error("Unexpected '" + token.text + "'");
    }
}