#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices are 0..n-1 (n >= 1). adj is an undirected tree. All ranges are half-open.
struct HeavyLight {
    int n;
    vector<int> parent, depth, size, heavy, head, pos, at;  // at[pos[v]] = v

    HeavyLight(const vector<vector<int>>& adj, int root = 0)
        : n(adj.size()), parent(n, -1), depth(n, 0), size(n, 1), heavy(n, -1),
          head(n, root), pos(n, 0), at(n) {
        vector<int> order = {root};                  // parents come before children
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (int c : adj[v]) if (c != parent[v]) {
                parent[c] = v; depth[c] = depth[v] + 1;
                order.push_back(c);
            }
        }
        for (int i = n - 1; i > 0; i--) {            // children before parents
            int v = order[i], p = parent[v];
            size[p] += size[v];
            if (heavy[p] == -1 || size[v] > size[heavy[p]]) heavy[p] = v;
        }
        for (int v : order) {
            at[pos[v]] = v;
            if (heavy[v] == -1) continue;            // v is a leaf
            head[heavy[v]] = head[v];                // the heavy child continues the path
            pos[heavy[v]] = pos[v] + 1;
            int next = pos[v] + 1 + size[heavy[v]];
            for (int c : adj[v]) if (c != parent[v] && c != heavy[v]) {
                head[c] = c;                         // a light child starts a new path
                pos[c] = next;
                next += size[c];
            }
        }
    }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            u = parent[head[u]];                     // jump from the deeper head
        }
        return depth[u] < depth[v] ? u : v;
    }

    // Calls f(l, r) for O(log n) ranges of positions that together are the path u..v.
    // With edges = true the range of the LCA itself is left out.
    template <class F> void path(int u, int v, F f, bool edges = false) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            f(pos[head[u]], pos[u] + 1);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);         // now u is the LCA
        if (pos[u] + edges <= pos[v]) f(pos[u] + edges, pos[v] + 1);
    }

    pair<int, int> subtree(int v) const { return {pos[v], pos[v] + size[v]}; }

    int kthAncestor(int v, int k) const {            // -1 if it does not exist
        if (k > depth[v]) return -1;
        while (pos[v] - pos[head[v]] < k) {
            k -= pos[v] - pos[head[v]] + 1;
            v = parent[head[v]];
        }
        return at[pos[v] - k];
    }
};
