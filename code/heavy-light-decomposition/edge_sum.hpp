#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "heavy-light-decomposition/hld.hpp"

// Every edge starts with weight 0. Add x to all edges of a path; sum of a path.
struct EdgeSums {
    HeavyLight hld;
    vector<long long> a, b;                          // two Fenwick trees

    EdgeSums(const vector<vector<int>>& adj) : hld(adj), a(hld.n + 1), b(hld.n + 1) {}

    void addFrom(int l, long long x) {               // add x to positions l, l+1, ...
        for (int i = l + 1; i < (int)a.size(); i += i & -i) a[i] += x, b[i] += x * l;
    }
    long long prefix(int r) const {                  // sum of positions 0..r-1
        long long sa = 0, sb = 0;
        for (int i = r; i > 0; i -= i & -i) sa += a[i], sb += b[i];
        return sa * r - sb;
    }
    void addPath(int u, int v, long long x) {
        hld.path(u, v, [&](int l, int r) { addFrom(l, x); addFrom(r, -x); }, true);
    }
    long long sumPath(int u, int v) const {
        long long s = 0;
        hld.path(u, v, [&](int l, int r) { s += prefix(r) - prefix(l); }, true);
        return s;
    }
};
