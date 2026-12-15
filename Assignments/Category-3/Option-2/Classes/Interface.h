//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
#include <string>

#include "TCalculator.h"
#include "TSymbolTable.hpp"
#include "TVariable.h"

// Which tree stores the variables
enum class ETreeType { BinarySearch, RedBlack };

// Console UI for the calculator. Borrows the symbol table, RunApp owns it.
class Interface {
public:
    explicit Interface(TSymbolTable<TVariable>* symbols);

    static ETreeType ChooseTreeType(); // Asks which tree to use, binary search tree by default

    void Run(); // Reads commands until "exit" or end of input
private:
    void HandleSet(const std::string& rest);    // set <name> = <number>
    void HandleCalc(const std::string& rest);   // calc <expression>

    TSymbolTable<TVariable>* symbols;
    TCalculator calculator;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
