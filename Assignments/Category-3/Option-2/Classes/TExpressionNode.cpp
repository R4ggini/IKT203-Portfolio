//
// Created by Lande on 15.12.2026.
//

#include "TExpressionNode.h"

#include <cmath>
#include <stdexcept>

TExpressionNode::TExpressionNode(double value) : type(EExpressionType::Number), value(value) {}

TExpressionNode::TExpressionNode(EExpressionType type, const std::string &operation, TExpressionNode *left, TExpressionNode *right)
    : type(type), operation(operation), left(left), right(right) {}

TExpressionNode::~TExpressionNode() {
    delete left;
    delete right;
}

double TExpressionNode::Evaluate() const {
    // Leaf node (base case)
    if (type == EExpressionType::Number) {
        return value;
    }

    // Left child first to adhere with postorder
    double leftNode = left->Evaluate();

    // Handle functions
    if (type == EExpressionType::Function) {
        if (operation == "ln") {
            if (leftNode <= 0) throw std::runtime_error("ln is only valid for numbers above 0");
            return std::log(leftNode);
        }
        if (operation == "log") {
            if (leftNode <= 0) throw std::runtime_error("log10 is only valid for numbers above 0");
            return std::log10(leftNode);
        }
        if (operation == "exp") {
            return std::exp(leftNode);
        }
    }

    // Evaluate right child
    double rightNode = right->Evaluate();

    switch (operation[0]) {
        case '+': return leftNode + rightNode;
        case '-': return leftNode - rightNode;
        case '*': return leftNode * rightNode;
        case '/':
            if (rightNode == 0) throw std::runtime_error("division by zero");
            return leftNode / rightNode;
        case '^': return std::pow(leftNode, rightNode);
        default: throw std::runtime_error("unknown operation");
    }
}
