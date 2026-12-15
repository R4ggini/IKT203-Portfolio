//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_GRAPHLOADER_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_GRAPHLOADER_H

#include "StructureReader.h"
#include "DataStructure.h"

class TGraphLoader {
public:
    static TGraph* Load(const std::string &aPath);
private:
    explicit TGraphLoader(TGraph* aGraph) : graph(aGraph) {}

    // Callbacks
    bool OnNodeRead(int aIndex, int aTotalCount, const std::string& aNode);
    bool OnEdgeRead(int aIndex, int aTotalCount, const std::string& aFrom, const std::string& aTo, float aWeight);

    TGraph* graph;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_GRAPHLOADER_H
