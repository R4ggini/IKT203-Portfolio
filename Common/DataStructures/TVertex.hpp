#pragma once

/**
* @file   TVertex.hpp
* @brief  Dear student, this file contains the definition of the TVertex class template, which represents a vertex in a graph data structure.
* 			  The TVertex class holds a name, a payload (which is typically a pointer to a specific object), and a list of incident edges.
* 				Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

// Add your template here:

//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TVERTEX_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TVERTEX_H
#include <string>
#include <utility>

#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TEdge.hpp"


class TVertex {
public:
    TVertex(std::string name, int index);
    TVertex(const TVertex&) = delete;
    TVertex& operator=(const TVertex&) = delete;

    const std::string& GetName() const;
    int GetIndex() const;
    void AddEdge(TEdge* edge); // Outgoing edge
    TLinkedList<TEdge>* GetEdges();

private:
    std::string name;
    int index;
    TLinkedList<TEdge> edgeList{false};
};

inline TVertex::TVertex(std::string  name, int index) : name(std::move(name)), index(index) {}

inline const std::string& TVertex::GetName() const {
    return name;
}

inline int TVertex::GetIndex() const {
    return index;
}

inline void TVertex::AddEdge(TEdge* edge) {
    edgeList.Append(edge);
}

inline TLinkedList<TEdge>* TVertex::GetEdges() {
    return &edgeList;
}



#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TVERTEX_H
