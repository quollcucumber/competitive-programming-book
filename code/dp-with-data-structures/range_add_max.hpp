#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions 0..n-1, all 0 at first. Add to a range, maximum of a range; n >= 1.
struct RangeAddMax {
    int n;
    vector<long long> best, extra;        // extra[v] is included in best[v], not below v
    RangeAddMax(int n) : n(n), best(4 * n, 0), extra(4 * n, 0) {}
    void add(int l, int r, long long x) { add(1, 0, n, l, r, x); }    // half-open [l, r)
    long long query(int l, int r) const { return query(1, 0, n, l, r); }
    void add(int v, int lo, int hi, int l, int r, long long x) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { best[v] += x; extra[v] += x; return; }
        int mid = (lo + hi) / 2;
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid, hi, l, r, x);
        best[v] = max(best[2 * v], best[2 * v + 1]) + extra[v];
    }
    long long query(int v, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return -4e18;
        if (l <= lo && hi <= r) return best[v];
        int mid = (lo + hi) / 2;
        return extra[v] + max(query(2 * v, lo, mid, l, r), query(2 * v + 1, mid, hi, l, r));
    }
};
