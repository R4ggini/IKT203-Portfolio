//
// Created by Lande on 15.12.2026.
//

#include "Interface.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

#include "TDijkstra.h"

Interface::Interface(TGraph* graph) : graph(graph) {
    source = graph->FindVertex("Seoul Hub");
    if (!source) source = graph->GetVertex(0);
}

void Interface::Run() {
    int input = 1;

    while (input != 0) {
        PrintMainMenu();
        input = ReadInt();

        switch (input) {
            case 1:
                PrintRoutingTable();
                break;
            case 2:
                ChangeSource();
                break;
            case 0:
                return;
            default:
                std::cout << "Invalid option" << std::endl;
                break;
        }
    }
}

void Interface::PrintMainMenu() {
    std::cout << "What do you wish to do?" << std::endl
    << "1. Print routing table from " << source->GetName() << std::endl
    << "2. Change source" << std::endl
    << "0. Exit" << std::endl;
}

void Interface::PrintRoutingTable() {
    TDijkstra dijkstra;
    dijkstra.Run(graph, source);

    std::cout << std::endl << "Routing table from " << source->GetName() << std::endl
        << std::left << std::setw(20) << "Destination" << std::right << std::setw(12) << "Cost" << "   Path" << std::endl
        << std::string(80, '-') << std::endl;

    for (int i = 0; i < graph->GetVertexCount(); i++) {
        TVertex* vertex = graph->GetVertex(i);
        float total = dijkstra.GetDistance(i);

        std::cout << std::left << std::setw(20) << vertex->GetName() << std::right;

        if (std::isinf(total)) {
            std::cout << std::setw(12) << "unreachable" << std::endl;
            continue;
        }

        std::string path = vertex->GetName();
        for (TVertex* step = dijkstra.GetPrevious(i); step; step = dijkstra.GetPrevious(step->GetIndex())) {
            path = step->GetName() + " -> " + path;
        }

        std::cout << std::setw(12) << total << "   " << path << std::endl;
    }
    std::cout << std::endl;
}

void Interface::ChangeSource() {
    std::cout << "Select a new source hub (current: " << source->GetName() << "):" << std::endl;
    for (int i = 0; i < graph->GetVertexCount(); i++) {
        std::cout << i << ": " << graph->GetVertex(i)->GetName() << std::endl;
    }

    int choice = ReadInt();
    if (std::cin.eof()) return;
    if (choice < 0 || choice >= graph->GetVertexCount()) {
        std::cout << "Invalid choice, source unchanged." << std::endl;
        return;
    }

    source = graph->GetVertex(choice);
    std::cout << "Source set to " << source->GetName() << std::endl << std::endl;
}

int Interface::ReadInt() {
    int value;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}
