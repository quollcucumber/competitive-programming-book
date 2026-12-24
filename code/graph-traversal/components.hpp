#pragma once
#include <bits/stdc++.h>
using namespace std;

// Undirected graph. comp[v] becomes the number of v's component: 0, 1, 2, ...
struct Components {
    const vector<vector<int>>& adj;
    vector<int> comp;
    int count = 0;

    Components(const vector<vector<int>>& g) : adj(g), comp(g.size(), -1) {
        for (int s = 0; s < (int)g.size(); s++)
            if (comp[s] == -1) {  // s was not reached from any earlier start
                dfs(s);
                count++;
            }
    }
    void dfs(int u) {
        comp[u] = count;          // mark on arrival, before looking at neighbours
        for (int v : adj[u])
            if (comp[v] == -1) dfs(v);
    }
};
