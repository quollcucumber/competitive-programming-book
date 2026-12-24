#pragma once
#include <bits/stdc++.h>
using namespace std;

struct CutEdge { int u, v; long long w; };

// One run of Karger's contraction. Returns the weight of a random cut (n >= 2, w >= 0),
// which is a given minimum cut with probability at least 2 / (n (n - 1)).
long long kargerOnce(int n, const vector<CutEdge>& edges, mt19937_64& rng) {
    vector<pair<double, int>> order;
    uniform_real_distribution<double> uniform(1e-18, 1.0);
    for (int i = 0; i < (int)edges.size(); i++)
        if (edges[i].w > 0) order.push_back({-log(uniform(rng)) / edges[i].w, i});
    sort(order.begin(), order.end());  // heavy edges tend to come early
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    auto find = [&](int v) {
        while (parent[v] != v) v = parent[v] = parent[parent[v]];
        return v;
    };
    int groups = n;
    for (auto [key, i] : order) {
        if (groups == 2) break;
        int a = find(edges[i].u), b = find(edges[i].v);
        if (a != b) parent[a] = b, groups--;
    }
    if (groups > 2) return 0;  // the graph was not connected
    long long cut = 0;
    for (auto& e : edges) if (find(e.u) != find(e.v)) cut += e.w;
    return cut;
}
