//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TDIJKSTRA_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TDIJKSTRA_H

#include <limits>
#include "DataStructure.h"

class TDijkstra {
public:
    TDijkstra() = default;
    ~TDijkstra() { delete[] distance; delete[] previous; delete[] visited; }

    // Prevents copying of data
    TDijkstra(const TDijkstra&) = delete;
    TDijkstra& operator=(const TDijkstra&) = delete;

    void Run(TGraph* graph, TVertex* source);
    float GetDistance(int i) const {
        if (!distance || i < 0 || i >= count) return std::numeric_limits<float>::infinity();
        return distance[i];
    }
    TVertex* GetPrevious(int i) const {
        if (!previous || i < 0 || i >= count) return nullptr;
        return previous[i];
    }

private:
    int count = 0;
    float* distance = nullptr;
    TVertex** previous = nullptr;
    bool* visited = nullptr;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TDIJKSTRA_H
