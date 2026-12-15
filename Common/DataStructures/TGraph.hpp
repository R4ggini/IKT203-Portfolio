#pragma once

/**
* @file   TGraph.hpp
* @brief  Dear student, this file contains the definition of the TGraph class template, which represents a graph data structure.
* 			  The TGraph class holds a collection of vertices and edges, and provides methods for inserting and retrieving them.
* 				Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

// Add your template here:
#include "DataStructures/TVertex.hpp"

class TGraph {
public:
    TGraph() = default;
    ~TGraph();

    TGraph(const TGraph&) = delete;
    TGraph& operator=(const TGraph&) = delete;

    void ReserveVertices(int count); // Makes room for at least count vertices
    void AddVertex(const std::string& name);
    TVertex* FindVertex(const std::string& name) const;
    bool AddEdge(const std::string& from, const std::string& to, float weight);

    int GetVertexCount() const;
    TVertex* GetVertex(int i) const;
private:
    void Grow(int newCapacity); // Moves the vertices into a bigger array

    TVertex** vertices = nullptr;
    int vertexCount = 0;
    int vertexCapacity = 0;
    TLinkedList<TEdge> edges{true};
};

inline TGraph::~TGraph() {
    for (int i = 0; i < vertexCount; i++) delete vertices[i];

    delete[] vertices;
}

inline void TGraph::ReserveVertices(int count) {
    if (count > vertexCapacity) Grow(count); // Never shrinks, never leaks
}

inline void TGraph::AddVertex(const std::string& name) {
    if (vertexCount == vertexCapacity) Grow(vertexCapacity == 0 ? 8 : vertexCapacity * 2);

    vertices[vertexCount] = new TVertex(name, vertexCount);
    vertexCount++;
}

inline void TGraph::Grow(int newCapacity) {
    TVertex** bigger = new TVertex*[newCapacity];
    for (int i = 0; i < vertexCount; i++) bigger[i] = vertices[i];

    delete[] vertices;
    vertices = bigger;
    vertexCapacity = newCapacity;
}

inline TVertex* TGraph::FindVertex(const std::string& name) const {
    for (int i = 0; i < vertexCount; i++) {
        if (vertices[i]->GetName() == name) return vertices[i];
    }
    return nullptr;
}

inline bool TGraph::AddEdge(const std::string& from, const std::string& to, float weight) {
    TVertex* fromVertex = FindVertex(from);
    TVertex* toVertex = FindVertex(to);
    if (!fromVertex || !toVertex) return false;

    auto edge = new TEdge{fromVertex, toVertex, weight};

    edges.Append(edge);
    fromVertex->AddEdge(edge);
    return true;
}

inline int TGraph::GetVertexCount() const {
    return vertexCount;
}

inline TVertex* TGraph::GetVertex(int i) const {
    if (i < 0 || i >= vertexCount) return nullptr;
    return vertices[i];
}
