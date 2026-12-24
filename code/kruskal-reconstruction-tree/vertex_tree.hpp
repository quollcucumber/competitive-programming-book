#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices are switched on in the given order (a permutation of 0..n-1).
// Returns parent[v] in the reconstruction tree, -1 for roots. Every parent is switched on
// later than its children. Just after v is switched on, its component = subtree of v.
vector<int> vertexReconstruction(const vector<vector<int>>& adj, const vector<int>& order) {
    int n = adj.size();
    vector<int> parent(n, -1), dsu(n);
    vector<char> on(n, 0);
    iota(dsu.begin(), dsu.end(), 0);
    auto find = [&](int x) {
        while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
        return x;
    };
    for (int v : order) {
        on[v] = 1;
        for (int u : adj[v]) if (on[u]) {
            int r = find(u);  // the last vertex added to u's component
            if (r != v) parent[r] = dsu[r] = v;
        }
    }
    return parent;
}
