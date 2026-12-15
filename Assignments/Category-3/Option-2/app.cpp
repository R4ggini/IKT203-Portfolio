#include "app.h"

#include "Classes/Interface.h"
#include "Classes/TBinarySearchTree.hpp"
#include "Classes/TRedBlackTree.hpp"
#include "Classes/TSymbolTable.hpp"
#include "Classes/TVariable.h"

int RunApp(int argc, char* argv[]) {
    // Owns every variable. The virtual destructor deletes the right tree.
    TSymbolTable<TVariable>* symbols = nullptr;
    if (Interface::ChooseTreeType() == ETreeType::RedBlack) {
        symbols = new TRedBlackTree<TVariable>();
    } else {
        symbols = new TBinarySearchTree<TVariable>();
    }

    Interface ui(symbols);
    ui.Run();

    delete symbols;
    return 0;
}
