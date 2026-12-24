#pragma once
#include <bits/stdc++.h>
using namespace std;

// Immediate dominators in a DAG. order is a topological order of all vertices.
// Returns idom, with idom[root] = root and idom[v] = -1 if root cannot reach v.
vector<int> dagDominators(const vector<vector<int>>& pred, const vector<int>& order,
                          int root) {
    int n = pred.size(), logn = max(1, (int)__lg(max(n, 1)) + 1);
    vector<int> idom(n, -1), depth(n, 0);
    vector<vector<int>> up(logn, vector<int>(n, root));  // up[k][v]: 2^k steps up
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        for (int k = 0; k < logn; k++)
            if ((depth[a] - depth[b]) >> k & 1) a = up[k][a];
        if (a == b) return a;
        for (int k = logn - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    };
    idom[root] = root;
    for (int v : order) {
        if (v == root) continue;
        int d = -1;
        for (int p : pred[v]) if (idom[p] != -1) d = d == -1 ? p : lca(d, p);
        if (d == -1) continue;  // unreachable
        idom[v] = d;
        depth[v] = depth[d] + 1;
        up[0][v] = d;
        for (int k = 1; k < logn; k++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    return idom;
}
