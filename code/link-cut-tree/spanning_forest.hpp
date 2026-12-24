#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "link-cut-tree/lct.hpp"

struct HeavierEdge {
    using T = pair<long long, int>;                      // (weight, node number)
    T operator()(const T& a, const T& b) const { return max(a, b); }
};

// Edges arrive one at a time. Keeps a minimum spanning forest of the edges so far.
struct GrowingSpanningForest {
    static constexpr long long LOW = LLONG_MIN;          // value of a node that is a vertex
    int n;
    LinkCut<pair<long long, int>, HeavierEdge> forest;   // 1..n vertices, n+1.. edges
    vector<pair<int, int>> ends;
    long long total = 0;

    GrowingSpanningForest(int n_, int maxEdges)
        : n(n_), forest(n + maxEdges, {LOW, 0}), ends(n + 1) {}

    void addEdge(int u, int v, long long w) {            // vertices are 1..n
        int e = ends.size();
        ends.push_back({u, v});
        if (u == v) return;
        if (forest.connected(u, v)) {
            auto [heaviest, old] = forest.path(u, v);
            if (heaviest <= w) return;
            forest.cut(old, ends[old].first);
            forest.cut(old, ends[old].second);
            total -= heaviest;
        }
        forest.set(e, {w, e});
        forest.link(u, e);
        forest.link(e, v);
        total += w;
    }
};
