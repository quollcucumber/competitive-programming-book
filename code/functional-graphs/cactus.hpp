#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj: a simple connected undirected graph on vertices 0..n-1, n >= 1.
// Finds the cycles of a cactus, or sets ok = false if some edge is on two cycles.
struct Cactus {
    const vector<vector<int>>& adj;
    vector<int> parent, depth;       // of the DFS tree, depth -1: not visited
    vector<char> onCycle;            // is the edge v - parent[v] on a cycle?
    vector<vector<int>> cycles;      // vertices in order around each cycle
    bool ok = true;

    Cactus(const vector<vector<int>>& g)
        : adj(g), parent(g.size(), -1), depth(g.size(), -1), onCycle(g.size(), 0) {
        depth[0] = 0;
        dfs(0);
    }
    void dfs(int v) {
        for (int u : adj[v]) {
            if (!ok) return;
            if (depth[u] == -1) {
                parent[u] = v;
                depth[u] = depth[v] + 1;
                dfs(u);
            } else if (depth[u] < depth[v] && u != parent[v]) {
                vector<int> cycle;                // back edge: climb from v to u
                for (int x = v; x != u; x = parent[x]) {
                    if (onCycle[x]) { ok = false; return; }
                    onCycle[x] = 1;
                    cycle.push_back(x);
                }
                cycle.push_back(u);
                cycles.push_back(cycle);
            }
        }
    }
};
