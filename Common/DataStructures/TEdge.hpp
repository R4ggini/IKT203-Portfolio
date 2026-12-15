#pragma once

/**
* @file   TEdge.hpp
* @brief  Dear student, this file contains the definition of the TEdge class template, which represents an edge in a graph data structure.
* 			  The TEdge class holds a source vertex, a destination vertex, and a weight for the edge.
* 				Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

// Add your template here:

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TEDGE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TEDGE_H
class TVertex;


struct TEdge {
    TVertex* from;
    TVertex* to;
    float weight;
};


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TEDGE_H
