#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gaussian-elimination/determinant.hpp"

struct Arc { int from, to; long long weight; };  // weight = number of copies, or any weight

// Sum over all trees whose arcs lead every vertex to root, of the product of arc
// weights. With all weights 1 this counts the trees. Vertices 0..n-1, n >= 1.
long long treesInto(int n, const vector<Arc>& arcs, int root) {
    Matrix L(n, Row(n, 0));
    for (auto [u, v, w] : arcs) {
        if (u == v) continue;
        L[u][u] = (L[u][u] + w) % MOD;        // total weight leaving u
        L[u][v] = (L[u][v] + MOD - w) % MOD;
    }
    L.erase(L.begin() + root);
    for (auto& row : L) row.erase(row.begin() + root);
    return determinant(L);
}

long long treesOutOf(int n, vector<Arc> arcs, int root) {
    for (auto& e : arcs) swap(e.from, e.to);
    return treesInto(n, arcs, root);
}

// Each undirected edge is given once.
long long spanningTrees(int n, vector<Arc> edges) {
    for (int i = 0, m = edges.size(); i < m; i++)
        edges.push_back({edges[i].to, edges[i].from, edges[i].weight});
    return treesInto(n, edges, 0);
}
