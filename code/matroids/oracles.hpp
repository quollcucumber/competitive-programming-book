#pragma once
#include <bits/stdc++.h>
using namespace std;

// An oracle keeps an independent set S and answers "is S + x still independent?".
// Elements are 0..size-1. add(x) may only be called when canAdd(x) is true.

struct GraphicMatroid {               // edges of a graph; independent = no cycle
    int n;                            // vertices are 0..n-1
    vector<pair<int, int>> edges;
    vector<int> parent;
    int find(int v) { return parent[v] == v ? v : parent[v] = find(parent[v]); }
    void clear() { parent.resize(n); iota(parent.begin(), parent.end(), 0); }
    bool canAdd(int x) { return find(edges[x].first) != find(edges[x].second); }
    void add(int x) { parent[find(edges[x].first)] = find(edges[x].second); }
};

struct PartitionMatroid {             // at most limit[c] elements of colour c
    vector<int> colour, limit, used;
    void clear() { used.assign(limit.size(), 0); }
    bool canAdd(int x) { return used[colour[x]] < limit[colour[x]]; }
    void add(int x) { used[colour[x]]++; }
};

struct XorMatroid {                   // no nonempty subset has xor 0
    vector<unsigned long long> value;
    array<unsigned long long, 64> basis;
    void clear() { basis.fill(0); }
    unsigned long long reduce(unsigned long long v) {
        for (int b = 63; b >= 0; b--) if (v >> b & 1) v ^= basis[b];  // basis[b] may be 0
        return v;
    }
    bool canAdd(int x) { return reduce(value[x]) != 0; }
    void add(int x) {
        unsigned long long v = reduce(value[x]);
        basis[63 - __builtin_clzll(v)] = v;
    }
};
