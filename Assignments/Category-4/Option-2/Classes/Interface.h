//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
#include "DataStructures/TGraph.hpp"
#include "DataStructures/TVertex.hpp"


class Interface {
public:
    Interface(TGraph* graph);

    void Run();
private:
    void PrintMainMenu();
    void PrintRoutingTable();
    void ChangeSource();
    int ReadInt();

    TVertex* source = nullptr;
    TGraph* graph = nullptr;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_INTERFACE_H
