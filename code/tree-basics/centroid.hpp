#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-basics/rooted.hpp"

// The one or two vertices whose removal leaves only pieces of at most n/2 vertices.
vector<int> centroids(const vector<vector<int>>& adj) {
    int n = adj.size();
    RootedTree t(adj, 0);
    vector<int> largest(n), result;             // largest[v] = biggest piece left without v
    for (int v = 0; v < n; v++) {
        largest[v] = max(largest[v], n - t.size[v]);              // the piece above v
        int p = t.parent[v];
        if (p != -1) largest[p] = max(largest[p], t.size[v]);     // a piece below p
    }
    for (int v = 0; v < n; v++)
        if (2 * largest[v] <= n) result.push_back(v);
    return result;
}
