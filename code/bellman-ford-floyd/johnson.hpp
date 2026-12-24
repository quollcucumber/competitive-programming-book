#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bellman-ford-floyd/potentials.hpp"
#include "dijkstra/heap.hpp"

// All distances in a sparse directed graph, UNREACHED if there is no path.
// Returns nothing if the graph has a negative cycle.
optional<vector<vector<long long>>> johnson(int n, const vector<Edge>& edges) {
    auto h = potentials(n, edges);
    if (!h) return nullopt;
    const vector<long long>& x = *h;
    vector<vector<pair<int, long long>>> adj(n);
    for (auto [u, v, w] : edges)
        adj[u].push_back({v, w + x[u] - x[v]});  // >= 0 by the choice of x
    vector<vector<long long>> d(n);
    for (int s = 0; s < n; s++) {
        d[s] = dijkstra(adj, s).dist;
        for (int v = 0; v < n; v++)
            if (d[s][v] != UNREACHED) d[s][v] += x[v] - x[s];
    }
    return d;
}
