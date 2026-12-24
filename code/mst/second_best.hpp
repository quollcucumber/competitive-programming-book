#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mst/kruskal.hpp"

const long long NONE = LLONG_MIN;
using Top = pair<long long, long long>;  // largest weight, next smaller weight

Top combine(Top a, Top b) {
    if (a.first < b.first) swap(a, b);
    long long next = a.first == b.first ? b.second : b.first;
    return {a.first, max(a.second, next)};
}

// strict = false: least weight of a spanning tree other than the one found.
// strict = true:  least weight that is larger than the minimum.
// Weights must be larger than NONE. nullopt if there is no such tree.
optional<long long> secondBest(int n, const vector<Edge>& edges, bool strict) {
    vector<int> tree = kruskal(n, edges);
    if (n == 0 || (int)tree.size() < n - 1) return nullopt;
    vector<bool> inTree(edges.size(), false);
    vector<vector<pair<int, long long>>> adj(n);
    long long total = 0;
    for (int i : tree) {
        auto [u, v, w] = edges[i];
        inTree[i] = true;
        total += w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    int L = 1;
    while ((1 << L) < n) L++;
    // up[k][v] = ancestor 2^k levels above v, or the root 0 if v is not that deep
    // top[k][v] = the two largest distinct weights on the way there
    vector<vector<int>> up(L, vector<int>(n, 0));
    vector<vector<Top>> top(L, vector<Top>(n, {NONE, NONE}));
    vector<int> depth(n, 0), order = {0};
    for (int i = 0; i < (int)order.size(); i++) {  // BFS, parents before children
        int u = order[i];
        for (int k = 1; k < L; k++) {
            int half = up[k - 1][u];
            up[k][u] = up[k - 1][half];
            top[k][u] = combine(top[k - 1][u], top[k - 1][half]);
        }
        for (auto [v, w] : adj[u]) {
            if (u != 0 && v == up[0][u]) continue;
            up[0][v] = u;
            top[0][v] = {w, NONE};
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }
    auto onPath = [&](int a, int b) {  // the two largest weights between a and b
        Top res = {NONE, NONE};
        auto lift = [&](int& v, int k) {
            res = combine(res, top[k][v]);
            v = up[k][v];
        };
        if (depth[a] < depth[b]) swap(a, b);
        for (int k = L - 1; k >= 0; k--)
            if (depth[a] - depth[b] >= (1 << k)) lift(a, k);
        if (a == b) return res;
        for (int k = L - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) lift(a, k), lift(b, k);
        lift(a, 0), lift(b, 0);
        return res;
    };
    optional<long long> best;
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v, w] = edges[i];
        if (inTree[i] || u == v) continue;
        auto [first, second] = onPath(u, v);
        long long out = strict && first == w ? second : first;
        if (out != NONE && (!best || total + w - out < *best)) best = total + w - out;
    }
    return best;
}
