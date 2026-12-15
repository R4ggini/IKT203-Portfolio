//
// Created by Lande on 04.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_LINKEDLISTTOARRAY_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_LINKEDLISTTOARRAY_H
#include "DataStructures/TLinkedList.hpp"

// The array only borrows the data, the list stays the owner
template<typename T>
T** LinkedListToArray(TLinkedList<T>* list) {
    auto** arr = new T*[list->GetSize()];

    TNode<T>* currentNode = list->GetHead()->GetNext();
    for (int i = 0; i < list->GetSize(); i++) {
        arr[i] = currentNode->GetData();
        currentNode = currentNode->GetNext();
    }
    
    return arr;
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_LINKEDLISTTOARRAY_H
