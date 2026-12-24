#pragma once
#include <bits/stdc++.h>
using namespace std;

// Directed graph, vertices 0..n-1. comp[v] is the component of v. Components are
// numbered in topological order: an edge v -> u always has comp[v] <= comp[u].
struct SCC {
    const vector<vector<int>>& adj;
    vector<int> comp, tin, low, st;  // comp[v] == -1: v not in a closed component
    int count = 0, timer = 0;

    SCC(const vector<vector<int>>& g)
        : adj(g), comp(g.size(), -1), tin(g.size(), -1), low(g.size()) {
        for (int v = 0; v < (int)g.size(); v++) if (tin[v] == -1) dfs(v);
        for (int& c : comp) c = count - 1 - c;  // sinks were found first: reverse
    }
    void dfs(int v) {
        tin[v] = low[v] = timer++;
        st.push_back(v);
        for (int u : adj[v]) {
            if (tin[u] == -1) {
                dfs(u);
                low[v] = min(low[v], low[u]);
            } else if (comp[u] == -1) {        // u is still on the stack
                low[v] = min(low[v], tin[u]);
            }
        }
        if (low[v] == tin[v]) {                // v was the first of its component
            int u;
            do {
                u = st.back();
                st.pop_back();
                comp[u] = count;
            } while (u != v);
            count++;
        }
    }
};
