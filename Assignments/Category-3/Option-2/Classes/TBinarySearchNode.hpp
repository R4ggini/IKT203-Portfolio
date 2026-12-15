//
// Created by Lande on 15.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TBSTNODE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TBSTNODE_H

// Node in a binary search tree. Owns its data.
template<typename T>
class TBinarySearchNode {
    public:
    TBinarySearchNode(T *data, TBinarySearchNode *left, TBinarySearchNode *right);
    ~TBinarySearchNode();

    TBinarySearchNode(const TBinarySearchNode&) = delete;
    TBinarySearchNode& operator=(const TBinarySearchNode&) = delete;

    // Getter functions
    T* GetData();
    TBinarySearchNode* GetLeft();
    TBinarySearchNode* GetRight();

    // Setter functions
    void SetData(T* data);
    void SetLeft(TBinarySearchNode* left);
    void SetRight(TBinarySearchNode* right);

private:
    T* data;
    TBinarySearchNode* left;
    TBinarySearchNode* right;
};

template <typename T>
TBinarySearchNode<T>::TBinarySearchNode(T* data, TBinarySearchNode* left, TBinarySearchNode* right)
    : data(data), left(left), right(right) {}

template <typename T>
TBinarySearchNode<T>::~TBinarySearchNode() {
    delete data;
}

template<typename T>
T* TBinarySearchNode<T>::GetData() {
    return data;
}

template<typename T>
TBinarySearchNode<T>* TBinarySearchNode<T>::GetLeft() {
    return left;
}

template<typename T>
TBinarySearchNode<T>* TBinarySearchNode<T>::GetRight() {
    return right;
}

template<typename T>
void TBinarySearchNode<T>::SetData(T* data) {
    this->data = data;
}

template<typename T>
void TBinarySearchNode<T>::SetLeft(TBinarySearchNode* left) {
    this->left = left;
}

template<typename T>
void TBinarySearchNode<T>::SetRight(TBinarySearchNode* right) {
    this->right = right;
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TBSTNODE_H
