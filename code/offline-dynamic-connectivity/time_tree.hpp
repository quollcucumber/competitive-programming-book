#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "offline-dynamic-connectivity/rollback_dsu.hpp"

// Times are 0..T-1. An edge added with [l, r) exists at times l, l+1, ..., r-1.
struct TimeTree {
    int T;
    vector<vector<pair<int, int>>> at;  // edges stored on each segment tree node
    TimeTree(int T) : T(T), at(4 * max(T, 1)) {}

    void addEdge(int l, int r, int u, int v) { if (l < r) add(1, 0, T, l, r, u, v); }
    // Calls visit(t, dsu) for every time t in increasing order.
    template <class F> void run(RollbackDSU& dsu, F visit) {
        if (T > 0) walk(1, 0, T, dsu, visit);
    }
private:
    void add(int node, int lo, int hi, int l, int r, int u, int v) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { at[node].push_back({u, v}); return; }
        int mid = (lo + hi) / 2;
        add(2 * node, lo, mid, l, r, u, v);
        add(2 * node + 1, mid, hi, l, r, u, v);
    }
    template <class F> void walk(int node, int lo, int hi, RollbackDSU& dsu, F& visit) {
        int snap = dsu.snapshot();
        for (auto [u, v] : at[node]) dsu.unite(u, v);
        if (hi - lo == 1) {
            visit(lo, dsu);
        } else {
            int mid = (lo + hi) / 2;
            walk(2 * node, lo, mid, dsu, visit);
            walk(2 * node + 1, mid, hi, dsu, visit);
        }
        dsu.rollback(snap);
    }
};
