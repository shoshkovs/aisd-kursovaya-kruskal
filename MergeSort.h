#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include "DynamicArray.h"

template <typename T>
void mergeHalves(DynamicArray<T>& items, int left, int middle, int right,
                 bool (*isLess)(const T&, const T&)) {
    DynamicArray<T> merged;
    int leftIndex = left;
    int rightIndex = middle;

    while (leftIndex < middle && rightIndex < right) {
        // при равенстве берём элемент слева, поэтому сортировка устойчивая
        if (isLess(items[rightIndex], items[leftIndex])) {
            merged.pushBack(items[rightIndex]);
            rightIndex++;
        } else {
            merged.pushBack(items[leftIndex]);
            leftIndex++;
        }
    }
    while (leftIndex < middle) {
        merged.pushBack(items[leftIndex]);
        leftIndex++;
    }
    while (rightIndex < right) {
        merged.pushBack(items[rightIndex]);
        rightIndex++;
    }

    for (int i = 0; i < merged.size(); i++) {
        items[left + i] = merged[i];
    }
}

template <typename T>
void mergeSortRange(DynamicArray<T>& items, int left, int right,
                    bool (*isLess)(const T&, const T&)) {
    if (right - left < 2) {
        return;
    }
    int middle = left + (right - left) / 2;
    mergeSortRange(items, left, middle, isLess);
    mergeSortRange(items, middle, right, isLess);
    mergeHalves(items, left, middle, right, isLess);
}

template <typename T>
void mergeSort(DynamicArray<T>& items, bool (*isLess)(const T&, const T&)) {
    mergeSortRange(items, 0, items.size(), isLess);
}

#endif
