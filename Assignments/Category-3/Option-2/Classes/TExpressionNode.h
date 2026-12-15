//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TEXPRESSIONTREE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TEXPRESSIONTREE_H
#include <string>

enum class EExpressionType {
    Number,     // Leaf node with num or value of variable
    Operator,   // + - * / ^ with two children
    Function,   // ln, log, exp with one child (left)
};

// Since this tree does not change root or change over time, it does not need a tree class
class TExpressionNode {
public:
    // Constructor for leaf nodes
    explicit TExpressionNode(double value);
    // Constructor for operator and functions
    TExpressionNode(EExpressionType, const std::string& operation, TExpressionNode* left, TExpressionNode* right = nullptr);

    // Delete method to avoid leaked memory
    ~TExpressionNode();

    double Evaluate() const;
private:
    EExpressionType type;
    double value;
    std::string operation;
    TExpressionNode* left = nullptr;
    TExpressionNode* right = nullptr;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TEXPRESSIONTREE_H
