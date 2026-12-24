#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mos-algorithm/mo.hpp"

// Number of different vertex values on each path u-v of a tree. 0 <= value[v] < n.
struct PathDistinct {
    int n;
    vector<int> value, tin, tout, order, depth;
    vector<vector<int>> up;  // up[j][v] = ancestor of v that is 2^j steps higher
    PathDistinct(const vector<vector<int>>& adj, const vector<int>& value)
        : n(adj.size()), value(value), tin(n), tout(n), depth(n),
          up(18, vector<int>(n, 0)) {
        dfs(0, 0, adj);
        for (int j = 1; j < 18; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }
    void dfs(int v, int parent, const vector<vector<int>>& adj) {
        up[0][v] = parent;
        tin[v] = order.size(); order.push_back(v);
        for (int u : adj[v]) if (u != parent) { depth[u] = depth[v] + 1; dfs(u, v, adj); }
        tout[v] = order.size(); order.push_back(v);
    }
    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        for (int j = 17; j >= 0; j--) if (depth[u] - (1 << j) >= depth[v]) u = up[j][u];
        if (u == v) return u;
        for (int j = 17; j >= 0; j--)
            if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }
        return up[0][u];
    }
    vector<int> solve(const vector<pair<int, int>>& paths) const {
        vector<MoQuery> qs;
        vector<int> top(paths.size(), -1);  // the LCA, when the range misses it
        for (int i = 0; i < (int)paths.size(); i++) {
            auto [u, v] = paths[i];
            if (tin[u] > tin[v]) swap(u, v);
            int w = lca(u, v);
            if (w == u) qs.push_back({tin[u], tin[v] + 1, i});
            else { qs.push_back({tout[u], tin[v] + 1, i}); top[i] = w; }
        }
        vector<int> cnt(n, 0), ans(paths.size());
        vector<char> on(n, 0);
        int distinct = 0;
        auto flip = [&](int v) {  // vertex v enters the set, or leaves it
            on[v] ^= 1;
            if (on[v]) { if (cnt[value[v]]++ == 0) distinct++; }
            else if (--cnt[value[v]] == 0) distinct--;
        };
        auto flipAt = [&](int i) { flip(order[i]); };
        runMo(2 * n, qs, flipAt, flipAt, [&](int id) {
            if (top[id] != -1) flip(top[id]);
            ans[id] = distinct;
            if (top[id] != -1) flip(top[id]);
        });
        return ans;
    }
};
