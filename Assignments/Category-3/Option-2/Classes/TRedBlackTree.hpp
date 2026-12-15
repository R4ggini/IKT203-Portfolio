//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_REDBLACKTREE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_REDBLACKTREE_H
#include <string>

#include "TRedBlackNode.hpp"
#include "TSymbolTable.hpp"

template<typename T>
class TRedBlackTree : public TSymbolTable<T> {
public:
    TRedBlackTree();
    ~TRedBlackTree() override;

    bool Insert(T* data) override; // Takes ownership of data, deletes it if the key already exists
    T* Search(const std::string &searchParam) override;

    TRedBlackTree(const TRedBlackTree&) = delete;
    TRedBlackTree& operator=(const TRedBlackTree&) = delete;
private:
    TRedBlackNode<T>* InsertRecursive(T *data, TRedBlackNode<T> *node);
    void ValidateRedNodeProperty(TRedBlackNode<T>* node);

    void LeftRotation(TRedBlackNode<T> *x);
    void RightRotation(TRedBlackNode<T> *x);

    void DeleteSubTree(TRedBlackNode<T>* node);

    TRedBlackNode<T>* nil;  // Shared black sentinel used for every leaf and as the root's parent
    TRedBlackNode<T>* root;
};

template<typename T>
TRedBlackTree<T>::TRedBlackTree() {
    nil = new TRedBlackNode<T>(nullptr, nullptr, nullptr, nullptr, EColor::Black);
    root = nil;
}

// Postorder
template<typename T>
void TRedBlackTree<T>::DeleteSubTree(TRedBlackNode<T>* node) {
    // Base case for end of tree
    if (node == nil) return;

    DeleteSubTree(node->GetLeft());
    DeleteSubTree(node->GetRight());

    delete node;
}

template<typename T>
TRedBlackTree<T>::~TRedBlackTree() {
    DeleteSubTree(root);
    delete nil;
}

template<typename T>
bool TRedBlackTree<T>::Insert(T *data) {
    // Checks if tree is empty
    if (root == nil) {
        root = new TRedBlackNode<T>(data, nil, nil, nil, EColor::Black);
        return true;
    }

    // Insert node
    TRedBlackNode<T>* node = InsertRecursive(data, root);

    // Key already exists, the tree owns the data so it cleans it up
    if (node == nullptr) {
        delete data;
        return false;
    }

    // Validate tree
    ValidateRedNodeProperty(node);
    return true;
}

// Searches recursively until it reaches an end node, and inserts the new data there
template<typename T>
TRedBlackNode<T>* TRedBlackTree<T>::InsertRecursive(T* data, TRedBlackNode<T>* node) {
    // Move to the left in the tree
    if (*data < *node->GetData()) {
        if (node->GetLeft() == nil) {
            // Add node to the left
            node->SetLeft(new TRedBlackNode<T>(data, node, nil, nil, EColor::Red));
            return node->GetLeft();
        }
        return InsertRecursive(data, node->GetLeft());
    }

    // Move to the right in the tree
    if (*node->GetData() < *data) {
        if (node->GetRight() == nil) {
            // Add node to the right
            node->SetRight(new TRedBlackNode<T>(data, node, nil, nil, EColor::Red));
            return node->GetRight();
        }
        return InsertRecursive(data, node->GetRight());
    }
    return nullptr;
}

template<typename T>
T* TRedBlackTree<T>::Search(const std::string &searchParam) {
    auto node = root;
    while (node != nil) {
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

template<typename T>
void TRedBlackTree<T>::ValidateRedNodeProperty(TRedBlackNode<T> *node) {
    if (node == nullptr) return;

    TRedBlackNode<T>* parent = node->GetParent();
    if (parent == nil) {                // Reached the root
        node->SetColor(EColor::Black); // Sets root as black
        return;
    }

    if (parent->GetColor() == EColor::Black) return; // If false: Red-Red parent-child

    TRedBlackNode<T>* grandparent = parent->GetParent();
    TRedBlackNode<T>* uncle;

    if (parent == grandparent->GetLeft()) {
        uncle = grandparent->GetRight();
    } else {
        uncle = grandparent->GetLeft();
    }

    // Depending on the uncle node, behavior differs
    // Recolor parent, uncle and grandparent, then validate upwards
    if (uncle->GetColor() == EColor::Red) {
        uncle->SetColor(EColor::Black);
        parent->SetColor(EColor::Black);
        grandparent->SetColor(EColor::Red);

        ValidateRedNodeProperty(grandparent);
    } else {
        // LL Rotation
        if (grandparent->GetLeft() == parent && parent->GetLeft() == node) {
            RightRotation(grandparent);
            parent->SetColor(EColor::Black);
        }
        // LR Rotation
        else if (grandparent->GetLeft() == parent && parent->GetRight() == node) {
            LeftRotation(parent);
            RightRotation(grandparent);
            node->SetColor(EColor::Black);
        }
        // RL Rotation
        else if (grandparent->GetRight() == parent && parent->GetLeft() == node) {
            RightRotation(parent);
            LeftRotation(grandparent);
            node->SetColor(EColor::Black);
        }
        // RR Rotation
        else {
            LeftRotation(grandparent);
            parent->SetColor(EColor::Black);
        }
        grandparent->SetColor(EColor::Red);
    }
}

template<typename T>
void TRedBlackTree<T>::LeftRotation(TRedBlackNode<T> *x) {
    TRedBlackNode<T>* y = x->GetRight();

    // Split up the parents and move the middle child
    x->SetRight(y->GetLeft());
    if (y->GetLeft() != nil) {
        y->GetLeft()->SetParent(x);
    }

    // Update parent of y
    y->SetParent(x->GetParent());
    // Check if x is a left, right or root node
    if (x->GetParent() == nil) {
        root = y;
    } else if (x == x->GetParent()->GetLeft()) {
        x->GetParent()->SetLeft(y);
    } else {
        x->GetParent()->SetRight(y);
    }

    // Put x under y
    y->SetLeft(x);
    x->SetParent(y);
}

// Same as left rotation, only swapped directionally
template<typename T>
void TRedBlackTree<T>::RightRotation(TRedBlackNode<T>* x) {
    TRedBlackNode<T>* y = x->GetLeft();

    // Move the middle child
    x->SetLeft(y->GetRight());
    if (y->GetRight() != nil) {
        y->GetRight()->SetParent(x);
    }

    // Update parent of y: unchanged
    y->SetParent(x->GetParent());
    if (x->GetParent() == nil) {
        root = y;
    } else if (x == x->GetParent()->GetLeft()) {
        x->GetParent()->SetLeft(y);
    } else {
        x->GetParent()->SetRight(y);
    }

    // Put x under y
    y->SetRight(x);
    x->SetParent(y);
}


#endif //IKT203_ALGORITHMS_DATASTRUCTURE_REDBLACKTREE_H
