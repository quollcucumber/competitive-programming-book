#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "centroid-decomposition/centroid_tree.hpp"

// Each vertex carries a weight, all 0 at first.
// add(v, x): weight of v += x.  sum(v): total of weight[u] * dist(u, v) over all u.
struct DistanceSums {
    CentroidTree tree;
    vector<long long> weight, sumHere, sumAbove;     // indexed by centroid

    DistanceSums(const WeightedTree& adj)
        : tree(adj), weight(adj.size()), sumHere(adj.size()), sumAbove(adj.size()) {}

    void add(int v, long long x) {
        for (auto [c, child, d] : tree.up[v]) {
            weight[c] += x;
            sumHere[c] += x * d;                     // distances to c
            if (child != -1) sumAbove[child] += x * d;   // the same, for v's piece only
        }
    }
    long long sum(int v) const {
        long long total = 0;
        for (auto [c, child, d] : tree.up[v]) {
            total += sumHere[c] + weight[c] * d;
            if (child != -1) total -= sumAbove[child] + weight[child] * d;
        }
        return total;
    }
};
