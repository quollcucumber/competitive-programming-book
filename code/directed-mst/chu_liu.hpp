#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Arc { int from, to; long long w; };

// Weight of a minimum arborescence rooted at root, or nullopt if none exists. O(n m).
optional<long long> chuLiu(int n, int root, vector<Arc> arcs) {
    long long total = 0;
    while (true) {
        vector<long long> low(n, LLONG_MAX);
        vector<int> pick(n, -1);                // where the cheapest arc into v starts
        for (auto& [u, v, w] : arcs) if (u != v && w < low[v]) low[v] = w, pick[v] = u;
        low[root] = 0;
        for (int v = 0; v < n; v++) {
            if (v != root && pick[v] == -1) return nullopt;
            total += low[v];
        }
        vector<int> id(n, -1), seen(n, -1);     // id: vertex number after contraction
        int groups = 0;
        for (int s = 0; s < n; s++) {
            int v = s;
            while (v != root && seen[v] == -1) seen[v] = s, v = pick[v];
            if (v != root && seen[v] == s && id[v] == -1) {     // a new cycle
                for (int u = pick[v]; u != v; u = pick[u]) id[u] = groups;
                id[v] = groups++;
            }
        }
        if (groups == 0) return total;
        for (int v = 0; v < n; v++) if (id[v] == -1) id[v] = groups++;
        for (auto& [u, v, w] : arcs) {
            w -= low[v];
            u = id[u];
            v = id[v];
        }
        n = groups;
        root = id[root];
    }
}
