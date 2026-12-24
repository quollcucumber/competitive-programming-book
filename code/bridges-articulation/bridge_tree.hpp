#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bridges-articulation/bridges.hpp"

// comp[v]: index of the 2-edge-connected component of v.
// tree[c]: neighbours of component c, one entry per bridge.
struct BridgeTree {
    vector<int> comp;
    vector<vector<int>> tree;

    BridgeTree(int n, const vector<pair<int, int>>& edges) : comp(n, -1) {
        Bridges g(n, edges);
        for (int s = 0; s < n; s++) {
            if (comp[s] != -1) continue;
            int c = tree.size();
            tree.push_back({});
            vector<int> todo = {s};
            comp[s] = c;
            while (!todo.empty()) {
                int v = todo.back();
                todo.pop_back();
                for (auto [u, id] : g.adj[v]) {
                    if (g.isBridge[id] || comp[u] != -1) continue;
                    comp[u] = c;
                    todo.push_back(u);
                }
            }
        }
        for (int i = 0; i < (int)edges.size(); i++) {
            if (!g.isBridge[i]) continue;
            int a = comp[edges[i].first], b = comp[edges[i].second];
            tree[a].push_back(b);
            tree[b].push_back(a);
        }
    }
};
