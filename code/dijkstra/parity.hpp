#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "dijkstra/heap.hpp"

// result[v][p] = smallest total weight of a walk from s to v whose number of edges
// is even (p = 0) or odd (p = 1). UNREACHED if there is none. All weights >= 0.
vector<array<long long, 2>> parityDistances(
        const vector<vector<pair<int, long long>>>& adj, int s) {
    int n = adj.size();
    vector<vector<pair<int, long long>>> layered(2 * n);  // state (v, p) is vertex 2v + p
    for (int u = 0; u < n; u++)
        for (auto [v, w] : adj[u])
            for (int p = 0; p < 2; p++)
                layered[2 * u + p].push_back({2 * v + (1 - p), w});
    vector<long long> dist = dijkstra(layered, 2 * s).dist;
    vector<array<long long, 2>> result(n);
    for (int v = 0; v < n; v++) result[v] = {dist[2 * v], dist[2 * v + 1]};
    return result;
}
