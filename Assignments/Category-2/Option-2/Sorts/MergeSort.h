//
// Created by Lande on 30.11.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_MERGESORT_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_MERGESORT_H
#include "DataStructures/TLinkedList.hpp"

// Sorts using operator< of T (for employees: last name, then first name)
template<typename T>
void MergeSortRecursive(TLinkedList<T>* list, int count) {
    // Base case
    if (count <= 1) {
        return;
    }

    // Split list into sub-lists
    auto list1 = new TLinkedList<T>(false);
    auto list2 = new TLinkedList<T>(false);

    TNode<T>* node = list->GetHead();
    for (int i = 0; i < count; i++) {
        node = node->GetNext();
        if (i < count / 2) {
            list1->Append(node->GetData());
        } else {
            list2->Append(node->GetData());
        }
    }

    // Recursively call function
    MergeSortRecursive(list1, count / 2);
    MergeSortRecursive(list2, count - count / 2);

    // Merge lists
    TNode<T>* list1Node = list1->GetHead()->GetNext();
    TNode<T>* list2Node = list2->GetHead()->GetNext();
    TNode<T>* listNode = list->GetHead()->GetNext();

    while (list1Node != list1->GetTail() && list2Node != list2->GetTail()) {
        if (*list1Node->GetData() < *list2Node->GetData()) {
            listNode->SetData(list1Node->GetData());
            listNode = listNode->GetNext();
            list1Node = list1Node->GetNext();
        } else {
            listNode->SetData(list2Node->GetData());
            listNode = listNode->GetNext();
            list2Node = list2Node->GetNext();
        }
    }

    // Iterate through remaining elements
    while (list1Node != list1->GetTail()) {
        listNode->SetData(list1Node->GetData());
        listNode = listNode->GetNext();
        list1Node = list1Node->GetNext();
    }

    while (list2Node != list2->GetTail()) {
        listNode->SetData(list2Node->GetData());
        listNode = listNode->GetNext();
        list2Node = list2Node->GetNext();
    }

    // Delete temp lists
    delete list1;
    delete list2;
}

template<typename T>
void MergeSort(TLinkedList<T>* list, int count) {
   MergeSortRecursive(list, count);
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_MERGESORT_H