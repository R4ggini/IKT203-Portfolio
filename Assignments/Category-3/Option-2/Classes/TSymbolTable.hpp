//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TSYMBOLTABLE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TSYMBOLTABLE_H
#include <string>

// Abstract symbol table. The calculator only talks to this, so any tree can be used.
template<typename T>
class TSymbolTable {
public:
    virtual ~TSymbolTable() = default; // Needed so delete through a base pointer runs the tree's destructor

    virtual bool Insert(T* data) = 0;  // deletes data if the key already exists
    virtual T* Search(const std::string& key) = 0;
};

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TSYMBOLTABLE_H
