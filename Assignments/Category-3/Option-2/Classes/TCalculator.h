//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TCALCULATOR_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TCALCULATOR_H
#include <string>

#include "TSymbolTable.hpp"
#include "TVariable.h"

// Tokenizes the input and inputs it into the binary tree
class TCalculator {
public:
    explicit TCalculator(TSymbolTable<TVariable>* symbols);

    // Returns the result
    // Will throw error if the syntax of the input is off
    double Evaluate(const std::string& expression) const;

private:
    TSymbolTable<TVariable>* symbols;
};

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TCALCULATOR_H
