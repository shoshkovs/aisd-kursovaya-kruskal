#ifndef DISJOINT_SET_UNION_H
#define DISJOINT_SET_UNION_H

#include "DynamicArray.h"

class DisjointSetUnion {
    DynamicArray<int> parent_;
    DynamicArray<int> rank_;

public:
    explicit DisjointSetUnion(int elementCount) : rank_(elementCount, 0) {
        for (int i = 0; i < elementCount; i++) {
            parent_.pushBack(i);
        }
    }

    int findRoot(int element) {
        int root = element;
        while (parent_[root] != root) {
            root = parent_[root];
        }
        while (parent_[element] != root) {
            int next = parent_[element];
            parent_[element] = root;
            element = next;
        }
        return root;
    }

    bool unite(int first, int second) {
        int firstRoot = findRoot(first);
        int secondRoot = findRoot(second);
        if (firstRoot == secondRoot) {
            return false;
        }
        if (rank_[firstRoot] < rank_[secondRoot]) {
            parent_[firstRoot] = secondRoot;
        } else if (rank_[firstRoot] > rank_[secondRoot]) {
            parent_[secondRoot] = firstRoot;
        } else {
            parent_[secondRoot] = firstRoot;
            rank_[firstRoot]++;
        }
        return true;
    }
};

#endif
