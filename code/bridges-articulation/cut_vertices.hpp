#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[v]: neighbours of v in an undirected graph, vertices 0..n-1.
struct CutVertices {
    const vector<vector<int>>& adj;
    vector<int> tin, low;
    vector<char> isCut;
    int timer = 0;

    CutVertices(const vector<vector<int>>& g)
        : adj(g), tin(g.size(), -1), low(g.size()), isCut(g.size(), 0) {
        for (int v = 0; v < (int)g.size(); v++) if (tin[v] == -1) dfs(v, true);
    }
    void dfs(int v, bool isRoot) {
        tin[v] = low[v] = timer++;
        int children = 0;
        for (int u : adj[v]) {
            if (tin[u] != -1) {
                low[v] = min(low[v], tin[u]);  // seeing the parent here is harmless
            } else {
                children++;
                dfs(u, false);
                low[v] = min(low[v], low[u]);
                if (!isRoot && low[u] >= tin[v]) isCut[v] = 1;
            }
        }
        if (isRoot && children >= 2) isCut[v] = 1;
    }
};
