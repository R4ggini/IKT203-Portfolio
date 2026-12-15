//
// Created by Lande on 15.12.2026.
//

#include "TGraphLoader.h"
#include <iostream>
TGraph* TGraphLoader::Load(const std::string& aPath) {
    TGraph* graph = new TGraph();
    TGraphLoader loader(graph);

    FNodeRead onNode = [&loader](int i, int n, const std::string& node) {
        return loader.OnNodeRead(i, n, node);
    };
    FEdgeRead onEdge = [&loader](int i, int n, const std::string& from,
                                 const std::string& to, float w) {
        return loader.OnEdgeRead(i, n, from, to, w);
    };

    ReadGraphFromFile(aPath, onNode, onEdge);
    return graph;
}

bool TGraphLoader::OnNodeRead(int aIndex, int aTotalCount, const std::string& aNode) {
    if (aIndex == 0) graph->ReserveVertices(aTotalCount);
    graph->AddVertex(aNode);
    return true;
}

bool TGraphLoader::OnEdgeRead(int, int, const std::string& aFrom,
                              const std::string& aTo, float aWeight) {
    if (!graph->AddEdge(aFrom, aTo, aWeight)) {
        std::cerr << "Unknown vertex in edge: " << aFrom << " -> " << aTo << std::endl;
        return false;
    }
    return true;
}