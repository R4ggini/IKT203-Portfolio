//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCH_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCH_H
#include "../Classes/TEmployee.h"

template<typename T>
int BinarySearchRecursive(T** arr, T* param , int min, int max) {
    // Not found, base case
    if (min > max) {
        return -1;
    }

    // Calculates the center of the array still in range
    int center = min + (max - min + 1) / 2;

    // Recursion
    if (*param < *arr[center]) {
        return BinarySearchRecursive(arr, param, min, center - 1);
    }
    if (*arr[center] < *param) {
        return BinarySearchRecursive(arr, param,center + 1, max);
    }

    // Found, base case
    return center;
}

template<typename T>
int BinarySearch(T** arr, T* param , int size) {
    return BinarySearchRecursive(arr, param, 0, size - 1);
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_BINARYSEARCH_H
