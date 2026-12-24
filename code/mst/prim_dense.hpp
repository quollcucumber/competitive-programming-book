#pragma once
#include <bits/stdc++.h>
using namespace std;

// cost(u, v) is the weight of edge u-v; every pair must have an edge. O(n^2).
// Returns the parent of each vertex in the tree, -1 for vertex 0.
template <class Cost>
vector<int> primDense(int n, Cost cost) {
    vector<int> parent(n, -1);
    vector<long long> best(n, LLONG_MAX);  // lightest edge from v into the tree
    vector<bool> inTree(n, false);
    if (n > 0) best[0] = LLONG_MIN;        // makes vertex 0 come first
    for (int round = 0; round < n; round++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!inTree[v] && (u == -1 || best[v] < best[u])) u = v;
        inTree[u] = true;
        for (int v = 0; v < n; v++) {
            if (inTree[v]) continue;
            long long c = cost(u, v);
            if (c < best[v]) best[v] = c, parent[v] = u;
        }
    }
    return parent;
}
