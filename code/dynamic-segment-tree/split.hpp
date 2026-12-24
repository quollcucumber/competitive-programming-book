#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "dynamic-segment-tree/count_forest.hpp"

// Cuts multiset a into {the k smallest elements, the rest}. Afterwards a is gone.
pair<int, int> splitByRank(CountForest& f, int a, long long k) {
    if (k <= 0) return {0, a};
    if (k >= f.t[a].cnt) return {a, 0};
    int b = f.newNode();                      // a keeps the small part, b gets the rest
    f.t[b].cnt = f.t[a].cnt - k;
    f.t[a].cnt = k;
    if (f.isLeaf(a)) return {a, b};           // equal keys on both sides
    long long c = f.t[f.t[a].left].cnt;
    if (k <= c) {                             // the cut is in the left half
        auto [small, rest] = splitByRank(f, f.t[a].left, k);
        f.t[b].right = f.t[a].right;
        f.t[a].right = 0;
        f.t[a].left = small;
        f.t[b].left = rest;
    } else {                                  // the cut is in the right half
        auto [small, rest] = splitByRank(f, f.t[a].right, k - c);
        f.t[a].right = small;
        f.t[b].right = rest;
    }
    return {a, b};
}

// Keys smaller than key go to the first part, the others to the second.
pair<int, int> splitByKey(CountForest& f, int a, int key) {
    return splitByRank(f, a, f.countLess(a, key));
}
