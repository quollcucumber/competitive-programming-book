#pragma once
#include <bits/stdc++.h>
using namespace std;

// Edges must be added in order of non-decreasing weight. Queries may come in between.
struct BottleneckDsu {
    static constexpr long long INF = LLONG_MAX;
    vector<int> parent, size;
    vector<long long> link;  // weight of the edge that linked x upwards

    BottleneckDsu(int n) : parent(n), size(n, 1), link(n, INF) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) const {                          // no path compression!
        while (parent[x] != x) x = parent[x];
        return x;
    }
    void addEdge(int u, int v, long long w) {
        u = find(u); v = find(v);
        if (u == v) return;
        if (size[u] > size[v]) swap(u, v);
        parent[u] = v; link[u] = w; size[v] += size[u];
    }
    long long bottleneck(int u, int v) const {       // INF if not connected, u != v
        long long worst = 0;
        while (u != v) {
            if (link[u] > link[v]) swap(u, v);       // u has the earlier link
            worst = link[u];
            if (worst == INF) return INF;
            u = parent[u];
        }
        return worst;
    }
};
