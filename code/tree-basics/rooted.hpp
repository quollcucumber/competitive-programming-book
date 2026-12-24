#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[v] lists the neighbours of v. Vertices are 0..n-1, the graph must be a tree, n >= 1.
struct RootedTree {
    vector<int> parent, depth, size, order;  // order: each vertex comes after its parent
    RootedTree(const vector<vector<int>>& adj, int root)
        : parent(adj.size(), -1), depth(adj.size(), 0), size(adj.size(), 1), order{root} {
        for (int i = 0; i < (int)order.size(); i++) {  // order doubles as the BFS queue
            int v = order[i];
            for (int w : adj[v]) if (w != parent[v]) {
                parent[w] = v;
                depth[w] = depth[v] + 1;
                order.push_back(w);
            }
        }
        for (int i = (int)order.size() - 1; i > 0; i--)  // children before parents
            size[parent[order[i]]] += size[order[i]];
    }
};
