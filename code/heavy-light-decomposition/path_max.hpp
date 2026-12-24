#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "heavy-light-decomposition/hld.hpp"

// One value per vertex. Change a value; maximum on a path or in a subtree.
struct TreeMax {
    HeavyLight hld;
    int n;
    vector<long long> seg;                           // leaves are seg[n .. 2n-1]

    TreeMax(const vector<vector<int>>& adj, const vector<long long>& value)
        : hld(adj), n(hld.n), seg(2 * n) {
        for (int v = 0; v < n; v++) seg[n + hld.pos[v]] = value[v];
        for (int i = n - 1; i > 0; i--) seg[i] = max(seg[2 * i], seg[2 * i + 1]);
    }
    void set(int v, long long x) {
        int i = n + hld.pos[v];
        for (seg[i] = x; i > 1; i /= 2) seg[i / 2] = max(seg[i], seg[i ^ 1]);
    }
    long long range(int l, int r) const {            // positions l..r-1
        long long best = LLONG_MIN;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) best = max(best, seg[l++]);
            if (r & 1) best = max(best, seg[--r]);
        }
        return best;
    }
    long long path(int u, int v) const {
        long long best = LLONG_MIN;
        hld.path(u, v, [&](int l, int r) { best = max(best, range(l, r)); });
        return best;
    }
    long long subtree(int v) const {
        auto [l, r] = hld.subtree(v);
        return range(l, r);
    }
};
