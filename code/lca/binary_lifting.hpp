#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices 0..n-1, adj must be a tree.
struct Lifting {
    int levels = 1;
    vector<int> depth, order;  // order: each vertex comes after its parent
    vector<vector<int>> up;    // up[j][v] = 2^j steps above v, or the root if too far
    Lifting(const vector<vector<int>>& adj, int root) : depth(adj.size()), order{root} {
        int n = adj.size();
        while ((1 << levels) < n) levels++;
        up.assign(levels, vector<int>(n, root));
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (int j = 1; j < levels; j++) up[j][v] = up[j - 1][up[j - 1][v]];
            for (int w : adj[v]) if (w != up[0][v]) {
                up[0][w] = v;
                depth[w] = depth[v] + 1;
                order.push_back(w);
            }
        }
    }
    int ancestor(int v, int k) const {  // k steps up, or -1 if that leaves the tree
        if (k > depth[v]) return -1;
        for (int j = 0; j < levels; j++) if (k >> j & 1) v = up[j][v];
        return v;
    }
    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        u = ancestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int j = levels - 1; j >= 0; j--)  // jump only while the two stay different
            if (up[j][u] != up[j][v]) u = up[j][u], v = up[j][v];
        return up[0][u];
    }
    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }
    int onPath(int u, int v, int k) const {  // k steps from u towards v, or -1 if k > dist
        int l = lca(u, v), a = depth[u] - depth[l], b = depth[v] - depth[l];
        if (k > a + b) return -1;
        return k <= a ? ancestor(u, k) : ancestor(v, a + b - k);
    }
};
