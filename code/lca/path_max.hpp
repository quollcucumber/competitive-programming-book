#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[v] holds pairs (neighbour, edge weight).
struct PathMax {
    static constexpr long long NONE = LLONG_MIN;  // maximum of no edges
    int levels = 1;
    vector<int> depth;
    vector<vector<int>> up;
    vector<vector<long long>> best;  // best[j][v] = largest of the 2^j edges above v
    PathMax(const vector<vector<pair<int, long long>>>& adj, int root) : depth(adj.size()) {
        int n = adj.size();
        while ((1 << levels) < n) levels++;
        up.assign(levels, vector<int>(n, root));
        best.assign(levels, vector<long long>(n, NONE));
        vector<int> order{root};
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (int j = 1; j < levels; j++) {
                int mid = up[j - 1][v];
                up[j][v] = up[j - 1][mid];
                best[j][v] = max(best[j - 1][v], best[j - 1][mid]);
            }
            for (auto [w, weight] : adj[v]) if (w != up[0][v]) {
                up[0][w] = v;
                best[0][w] = weight;
                depth[w] = depth[v] + 1;
                order.push_back(w);
            }
        }
    }
    long long query(int u, int v) const {  // largest edge on the path
        long long result = NONE;
        auto jump = [&](int& x, int j) { result = max(result, best[j][x]); x = up[j][x]; };
        if (depth[u] < depth[v]) swap(u, v);
        int lift = depth[u] - depth[v];
        for (int j = 0; j < levels; j++) if (lift >> j & 1) jump(u, j);
        if (u == v) return result;
        for (int j = levels - 1; j >= 0; j--)
            if (up[j][u] != up[j][v]) jump(u, j), jump(v, j);
        jump(u, 0), jump(v, 0);  // the last edge on each side
        return result;
    }
};
