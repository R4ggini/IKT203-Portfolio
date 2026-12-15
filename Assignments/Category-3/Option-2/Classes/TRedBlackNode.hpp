//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TRBNODE_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TRBNODE_H

enum class EColor {Red, Black};

template<typename T>
class TRedBlackNode {
    public:
    TRedBlackNode(T *data, TRedBlackNode *parent, TRedBlackNode *left, TRedBlackNode *right, EColor color);
    ~TRedBlackNode();

    TRedBlackNode(const TRedBlackNode&) = delete;
    TRedBlackNode& operator=(const TRedBlackNode&) = delete;

    // Getter functions
    T* GetData();
    TRedBlackNode* GetLeft();
    TRedBlackNode* GetRight();
    TRedBlackNode* GetParent();
    EColor GetColor() const;

    // Setter functions
    void SetData(T* data);
    void SetLeft(TRedBlackNode* left);
    void SetRight(TRedBlackNode* right);
    void SetParent(TRedBlackNode* parent);
    void SetColor(EColor color);

private:
    T* data;
    TRedBlackNode* parent;
    TRedBlackNode* left;
    TRedBlackNode* right;
    EColor color;
};

template <typename T>
TRedBlackNode<T>::TRedBlackNode(T* data,
    TRedBlackNode* parent,
    TRedBlackNode* left,
    TRedBlackNode* right,
    const EColor color)
    : data(data), parent(parent), left(left), right(right), color(color) {}

template <typename T>
TRedBlackNode<T>::~TRedBlackNode() {
    delete data;
}

template<typename T>
T* TRedBlackNode<T>::GetData() {
    return data;
}

template<typename T>
TRedBlackNode<T>* TRedBlackNode<T>::GetLeft() {
    return left;
}

template<typename T>
TRedBlackNode<T>* TRedBlackNode<T>::GetRight() {
    return right;
}

template<typename T>
TRedBlackNode<T>* TRedBlackNode<T>::GetParent() {
    return parent;
}

template<typename T>
EColor TRedBlackNode<T>::GetColor() const {
    return color;
}

template<typename T>
void TRedBlackNode<T>::SetData(T* data) {
    this->data = data;
}

template<typename T>
void TRedBlackNode<T>::SetLeft(TRedBlackNode* left) {
    this->left = left;
}

template<typename T>
void TRedBlackNode<T>::SetRight(TRedBlackNode* right) {
    this->right = right;
}

template<typename T>
void TRedBlackNode<T>::SetParent(TRedBlackNode* parent) {
    this->parent = parent;
}

template<typename T>
void TRedBlackNode<T>::SetColor(EColor color) {
    this->color = color;
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TRBNODE_H
