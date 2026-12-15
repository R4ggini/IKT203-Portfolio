//
// Created by Lande on 15.12.2026.
//

#include "TDijkstra.h"

#include "THeapEntry.h"

void TDijkstra::Run(TGraph* graph, TVertex* source) {
    if (!graph || !source) return;

    // Ensures data wont be lost if function is rerun
    delete[] distance;
    delete[] previous;
    delete[] visited;

    // Initializes arrays
    int n = graph->GetVertexCount();
    count = n;
    distance = new float[n];
    previous = new TVertex*[n];
    visited = new bool[n];

    for (int i = 0; i < n; i++) {
        distance[i] = std::numeric_limits<float>::infinity();
        previous[i] = nullptr;
        visited[i] = false;
    }

    distance[source->GetIndex()] = 0.0f;

    // Main logic of Dijkstra's
    TPriorityQueue<THeapEntry> heap;
    heap.Push({0.0f, source});

    while (!heap.IsEmpty()) {
        THeapEntry current = heap.Pop(); // Gets the closest vertex

        TVertex* vertex = current.vertex;
        int vertexIndex = vertex->GetIndex();

        // Skip if already visited
        if (visited[vertexIndex]) continue;
        visited[vertexIndex] = true;

        // Update values for all adjacent verticies
        TLinkedList<TEdge>* edges = vertex->GetEdges();
        for (TNode<TEdge>* node = edges->GetHead()->GetNext(); node != edges->GetTail(); node = node->GetNext()) {
            TEdge* edge = node->GetData();
            int edgeIndex = edge->to->GetIndex();

            float newDistance = distance[vertexIndex] + edge->weight;
            if (newDistance < distance[edgeIndex]) {
                distance[edgeIndex] = newDistance;
                previous[edgeIndex] = vertex;
                heap.Push({newDistance, edge->to});
            }
        }
    }
}
