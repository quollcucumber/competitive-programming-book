#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Trail {
    bool exists = false;
    vector<int> vertices, edges;  // edges[i] joins vertices[i] and vertices[i + 1]
};

// Eulerian trail of a graph with vertices 0..n-1, n >= 1. Self-loops and parallel
// edges are fine. If a closed trail exists, the result is closed.
Trail eulerTrail(int n, const vector<pair<int, int>>& edges, bool directed) {
    int m = edges.size();
    vector<vector<pair<int, int>>> adj(n);     // (neighbour, edge index)
    vector<int> diff(n, 0);                    // out - in, or the plain degree
    for (int i = 0; i < m; i++) {
        auto [a, b] = edges[i];
        adj[a].push_back({b, i});
        if (!directed) adj[b].push_back({a, i});
        diff[a]++;
        diff[b] += directed ? -1 : 1;
    }
    int start = m ? edges[0].first : 0, special = 0;
    for (int v = 0; v < n; v++) {
        int d = directed ? diff[v] : diff[v] % 2;
        if (d == 0) continue;
        if (abs(d) > 1) return {};
        special++;
        if (d == 1) start = v;
    }
    if (special > 2) return {};

    Trail t;
    vector<char> used(m, 0);
    vector<pair<int, int>> path = {{start, -1}};  // (vertex, edge we came by)
    while (!path.empty()) {
        auto [v, cameBy] = path.back();
        while (!adj[v].empty() && used[adj[v].back().second]) adj[v].pop_back();
        if (adj[v].empty()) {                     // stuck at v: write it down
            t.vertices.push_back(v);
            if (cameBy != -1) t.edges.push_back(cameBy);
            path.pop_back();
        } else {
            auto [u, id] = adj[v].back();
            used[id] = 1;
            path.push_back({u, id});
        }
    }
    reverse(t.vertices.begin(), t.vertices.end());
    reverse(t.edges.begin(), t.edges.end());
    t.exists = (int)t.edges.size() == m;          // false: edges in several pieces
    return t;
}
