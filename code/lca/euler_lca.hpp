#pragma once
#include <bits/stdc++.h>
using namespace std;

// O(n log n) to build, O(1) per query.
struct DfsLca {
    vector<int> pos, vertexAt;  // pos[v] = position of v in the DFS order, and its inverse
    vector<vector<int>> low;    // low[j][i] = min pos[parent] over positions i .. i+2^j-1
    DfsLca(const vector<vector<int>>& adj, int root) : pos(adj.size()) {
        int n = adj.size();
        low.assign(1, vector<int>(n, 0));
        vector<pair<int, int>> stack{{root, -1}};
        while (!stack.empty()) {
            auto [v, p] = stack.back();
            stack.pop_back();
            pos[v] = vertexAt.size();
            vertexAt.push_back(v);
            if (p != -1) low[0][pos[v]] = pos[p];
            for (int w : adj[v]) if (w != p) stack.push_back({w, v});
        }
        for (int j = 1; (1 << j) <= n; j++) {
            low.push_back(low[j - 1]);
            for (int i = 0; i + (1 << j) <= n; i++)
                low[j][i] = min(low[j - 1][i], low[j - 1][i + (1 << (j - 1))]);
        }
    }
    int lca(int u, int v) const {
        if (u == v) return u;
        int l = min(pos[u], pos[v]) + 1, r = max(pos[u], pos[v]) + 1;  // half-open [l, r)
        int j = __lg(r - l);
        return vertexAt[min(low[j][l], low[j][r - (1 << j)])];
    }
};
