//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCHTREE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCHTREE_H
#include <string>

#include "TBinarySearchNode.hpp"
#include "TSymbolTable.hpp"

// Unbalanced binary search tree
// Owns every node and its data
template<typename T>
class TBinarySearchTree : public TSymbolTable<T> {
public:
    TBinarySearchTree() = default;
    ~TBinarySearchTree() override;

    bool Insert(T* data) override; // deletes data if the key already exists
    T* Search(const std::string &searchParam) override;

    TBinarySearchTree(const TBinarySearchTree&) = delete;
    TBinarySearchTree& operator=(const TBinarySearchTree&) = delete;
private:
    TBinarySearchNode<T>* InsertRecursive(T *data, TBinarySearchNode<T> *node);

    void DeleteSubTree(TBinarySearchNode<T>* node);

    TBinarySearchNode<T>* root = nullptr; // Empty tree, leaves are nullptr
};

// Postorder
template<typename T>
void TBinarySearchTree<T>::DeleteSubTree(TBinarySearchNode<T>* node) {
    // Base case for end of tree
    if (node == nullptr) return;

    DeleteSubTree(node->GetLeft());
    DeleteSubTree(node->GetRight());

    delete node;
}

template<typename T>
TBinarySearchTree<T>::~TBinarySearchTree() {
    DeleteSubTree(root);
}

template<typename T>
bool TBinarySearchTree<T>::Insert(T *data) {
    // Checks if tree is empty
    if (root == nullptr) {
        root = new TBinarySearchNode<T>(data, nullptr, nullptr);
        return true;
    }

    // Insert node
    TBinarySearchNode<T>* node = InsertRecursive(data, root);

    // Key already exists, the tree owns the data so it cleans it up
    if (node == nullptr) {
        delete data;
        return false;
    }
    return true;
}

// Searches recursively until it reaches an end node, and inserts the new data there
template<typename T>
TBinarySearchNode<T>* TBinarySearchTree<T>::InsertRecursive(T* data, TBinarySearchNode<T>* node) {
    // Move to the left in the tree
    if (*data < *node->GetData()) {
        if (node->GetLeft() == nullptr) {
            // Add node to the left
            node->SetLeft(new TBinarySearchNode<T>(data, nullptr, nullptr));
            return node->GetLeft();
        }
        return InsertRecursive(data, node->GetLeft());
    }

    // Move to the right in the tree
    if (*node->GetData() < *data) {
        if (node->GetRight() == nullptr) {
            // Add node to the right
            node->SetRight(new TBinarySearchNode<T>(data, nullptr, nullptr));
            return node->GetRight();
        }
        return InsertRecursive(data, node->GetRight());
    }
    return nullptr;
}

template<typename T>
T* TBinarySearchTree<T>::Search(const std::string &searchParam) {
    auto node = root;
    while (node != nullptr) {
        if (searchParam < *node->GetData()) {
            node = node->GetLeft();
        } else if (*node->GetData() < searchParam) {
            node = node->GetRight();
        } else {
            return node->GetData();
        }
    }
    return nullptr;
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCHTREE_H
