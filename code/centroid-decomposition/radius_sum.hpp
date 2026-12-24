#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "centroid-decomposition/centroid_tree.hpp"

// Tree with all edge lengths 1, weights on vertices.
// add(v, x): weight of v += x.  within(v, r): total weight at distance <= r from v.
struct RadiusSums {
    CentroidTree tree;
    vector<vector<long long>> here, above;           // Fenwick trees indexed by distance

    RadiusSums(const WeightedTree& adj) : tree(adj), here(adj.size()), above(adj.size()) {
        auto grow = [](vector<long long>& f, long long d) {
            if ((long long)f.size() < d + 2) f.resize(d + 2);
        };
        for (auto& list : tree.up) for (auto [c, child, d] : list) {
            grow(here[c], d);
            if (child != -1) grow(above[child], d);
        }
    }
    static void put(vector<long long>& f, int d, long long x) {
        for (int i = d + 1; i < (int)f.size(); i += i & -i) f[i] += x;
    }
    static long long get(const vector<long long>& f, long long r) {   // distances 0..r
        long long s = 0;
        for (int i = min(r + 1, (long long)f.size() - 1); i > 0; i -= i & -i) s += f[i];
        return s;
    }
    void add(int v, long long x) {
        for (auto [c, child, d] : tree.up[v]) {
            put(here[c], d, x);
            if (child != -1) put(above[child], d, x);
        }
    }
    long long within(int v, long long r) const {
        long long total = 0;
        for (auto [c, child, d] : tree.up[v]) if (d <= r) {
            total += get(here[c], r - d);
            if (child != -1) total -= get(above[child], r - d);
        }
        return total;
    }
};
