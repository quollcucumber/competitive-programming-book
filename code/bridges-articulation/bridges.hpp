#pragma once
#include <bits/stdc++.h>
using namespace std;

// Undirected graph, vertices 0..n-1, parallel edges and self-loops allowed.
// isBridge[i] tells whether edges[i] is a bridge.
struct Bridges {
    vector<vector<pair<int, int>>> adj;  // adj[v]: (neighbour, edge index)
    vector<int> tin, low;                // tin[v] == -1: not visited yet
    vector<char> isBridge;
    int timer = 0;

    Bridges(int n, const vector<pair<int, int>>& edges)
        : adj(n), tin(n, -1), low(n), isBridge(edges.size(), 0) {
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [a, b] = edges[i];
            adj[a].push_back({b, i});
            adj[b].push_back({a, i});
        }
        for (int v = 0; v < n; v++) if (tin[v] == -1) dfs(v, -1);
    }
    void dfs(int v, int parentEdge) {
        tin[v] = low[v] = timer++;
        for (auto [u, id] : adj[v]) {
            if (id == parentEdge) continue;       // skip this one edge, not the vertex
            if (tin[u] != -1) {
                low[v] = min(low[v], tin[u]);     // back edge (or its other end)
            } else {
                dfs(u, id);
                low[v] = min(low[v], low[u]);
                if (low[u] > tin[v]) isBridge[id] = 1;
            }
        }
    }
};
