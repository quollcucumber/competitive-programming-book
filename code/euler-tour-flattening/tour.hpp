#pragma once
#include <bits/stdc++.h>
using namespace std;

// The subtree of v occupies positions in[v], in[v]+1, ..., out[v]-1.
struct Tour {
    const vector<vector<int>>& adj;  // the graph must outlive this object
    vector<int> in, out, parent, depth, vertexAt;
    Tour(const vector<vector<int>>& g, int root)
        : adj(g), in(g.size()), out(g.size()), parent(g.size(), -1), depth(g.size(), 0) {
        dfs(root);
    }
    void dfs(int v) {
        in[v] = vertexAt.size();
        vertexAt.push_back(v);
        for (int w : adj[v]) if (w != parent[v]) {
            parent[w] = v;
            depth[w] = depth[v] + 1;
            dfs(w);
        }
        out[v] = vertexAt.size();
    }
    bool isAncestor(int a, int v) const {  // true also when a == v
        return in[a] <= in[v] && in[v] < out[a];
    }
};
