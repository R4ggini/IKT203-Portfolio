//
// Created by Lande on 04.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_QUICKSORT_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_QUICKSORT_H

// Returns true if a should be placed before b
template<typename T>
using FCompare = bool (*)(const T* a, const T* b);

template<typename T>
int Partition(T** arr, int low, int high, FCompare<T> compare) {
    // Choose pivot
    T* pivot = arr[high];
    int i = low;  // pos of place for next smaller element

    // Move smaller elements to the left
    for (int j = low; j < high; j++) {
        if (compare(arr[j], pivot)) {
            T* temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
        }
    }

    // Move pivot
    T* temp = arr[high];
    arr[high] = arr[i];
    arr[i] = temp;
    return i;
}

template<typename T>
void QuickSortRecursive(T** arr, const int low, const int high, FCompare<T> compare) {
    if (low >= high) return;

    int pivot = Partition(arr, low, high, compare);

    QuickSortRecursive(arr, low, pivot - 1, compare);
    QuickSortRecursive(arr, pivot + 1, high, compare);
}

template<typename T>
void QuickSort(T** arr, const int size, FCompare<T> compare) {
    QuickSortRecursive(arr, 0, size - 1, compare);
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_QUICKSORT_H
