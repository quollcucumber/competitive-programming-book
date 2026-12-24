#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lca/binary_lifting.hpp"

struct PathAdd { int u, v; long long x; };  // add x to everything on the path u..v

// Final value of every vertex, starting from zero.
vector<long long> addOnVertices(const Lifting& t, const vector<PathAdd>& adds) {
    vector<long long> d(t.depth.size(), 0);
    int root = t.order[0];
    for (auto [u, v, x] : adds) {
        int l = t.lca(u, v);
        d[u] += x, d[v] += x, d[l] -= x;
        if (l != root) d[t.up[0][l]] -= x;
    }
    for (int i = (int)t.order.size() - 1; i > 0; i--)  // children before parents
        d[t.up[0][t.order[i]]] += d[t.order[i]];
    return d;
}

// Final value of every edge; the edge from v to its parent is stored at v (root: ignore).
vector<long long> addOnEdges(const Lifting& t, const vector<PathAdd>& adds) {
    vector<long long> d(t.depth.size(), 0);
    for (auto [u, v, x] : adds) d[u] += x, d[v] += x, d[t.lca(u, v)] -= 2 * x;
    for (int i = (int)t.order.size() - 1; i > 0; i--)
        d[t.up[0][t.order[i]]] += d[t.order[i]];
    return d;
}
