#pragma once

/**
* @file   TPriorityQueue.hpp
* @brief  Dear student, this file contains the definition of the TPriorityQueue class template, which represents a priority queue data structure.
* 			  The TPriorityQueue class is implemented as a binary heap and provides methods for enqueuing and dequeuing elements based on their priority.
* 				Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

// Add your template here:
#include <stdexcept>
#include "TCollection.hpp"

template<typename T>
class TPriorityQueue : public TCollection<T> {
public:
    TPriorityQueue();
    ~TPriorityQueue();

    TPriorityQueue(const TPriorityQueue&) = delete;
    TPriorityQueue& operator=(const TPriorityQueue&) = delete;

    void Push(const T& element);
    T Pop();
    void Clear() override;
private:
    void Grow();
    void SiftUp(int i);
    void SiftDown(int i);

    static int Parent(int i) { return (i - 1) / 2; }
    static int Left(int i) { return 2 * i + 1; }
    static int Right(int i) { return 2 * i + 2; }

    T* items;
    int capacity;
};

template<typename T>
TPriorityQueue<T>::TPriorityQueue() {
    capacity = 1;
    items = new T[capacity];
}

template<typename T>
TPriorityQueue<T>::~TPriorityQueue() {
    delete[] items;
}

template<typename T>
void TPriorityQueue<T>::Push(const T& element) {
    items[this->size++] = element;
    SiftUp(this->size - 1);
    if (this->size >= capacity) {
        Grow();
    }
}

template<typename T>
T TPriorityQueue<T>::Pop() {
    if (this->IsEmpty()) throw std::out_of_range("Pop on empty priority queue");

    // Gets first item in min-heap
    T item = items[0];
    this->size--;

    items[0] = items[this->size]; // Replaces item at root
    SiftDown(0);

    return item;
}

template<typename T>
void TPriorityQueue<T>::Clear() {
    this->size = 0;
    capacity = 1;

    delete [] items;
    items = new T[capacity];
}

template<typename T>
void TPriorityQueue<T>::Grow() {
    T* biggerArray = new T[capacity * 2];
    for (int i = 0; i < this->size; i++) {
        biggerArray[i] = items[i];
    }
    delete[] items;
    items = biggerArray;
    capacity = 2 * capacity;
}

template<typename T>
void TPriorityQueue<T>::SiftUp(int i) {
    // Repeats for as long as it can go
    while (i > 0 && items[i] < items[Parent(i)]) {
        auto temp = items[Parent(i)];
        items[Parent(i)] = items[i];
        items[i] = temp;
        i = Parent(i);
    }
}

template<typename T>
void TPriorityQueue<T>::SiftDown(int i) {
    while (true) {
        int smallest = i;

        if (Left(i) < this->size && items[Left(i)] < items[smallest]) smallest = Left(i);
        if (Right(i) < this->size && items[Right(i)] < items[smallest]) smallest = Right(i);

        if (smallest == i) return;

        auto temp = items[smallest];
        items[smallest] = items[i];
        items[i] = temp;

        i = smallest;
    }
}