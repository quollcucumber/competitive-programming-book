#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "kruskal-reconstruction-tree/krt.hpp"

// Vertices have values that change. Sum over everything reachable by edges of weight <= w.
struct ReachSums {
    ReconstructionTree tree;
    vector<long long> f;                             // Fenwick tree over leaf positions

    ReachSums(int n, const vector<WeightedEdge>& edges) : tree(n, edges), f(n + 1) {}
    void add(int v, long long x) {
        for (int i = tree.pos[v] + 1; i < (int)f.size(); i += i & -i) f[i] += x;
    }
    long long prefix(int r) const {
        long long s = 0;
        for (int i = r; i > 0; i -= i & -i) s += f[i];
        return s;
    }
    long long reach(int v, long long w) const {
        int x = tree.component(v, w);
        return prefix(tree.last[x]) - prefix(tree.first[x]);
    }
};
