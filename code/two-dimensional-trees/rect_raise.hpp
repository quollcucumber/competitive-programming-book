#pragma once
#include <bits/stdc++.h>
using namespace std;

// One dimension: raise a range to at least v, maximum over a range. Starts at 0.
// Ranges must not be empty.
struct RaiseTree {
    int n;
    vector<int> mx, tag;                  // tag: applied to the whole node

    explicit RaiseTree(int n) : n(n), mx(4 * n), tag(4 * n) {}
    void raise(int l, int r, int v) { raise(1, 0, n, l, r, v); }
    void raise(int x, int lo, int hi, int l, int r, int v) {
        if (r <= lo || hi <= l) return;
        mx[x] = max(mx[x], v);
        if (l <= lo && hi <= r) { tag[x] = max(tag[x], v); return; }
        int mid = (lo + hi) / 2;
        raise(2 * x, lo, mid, l, r, v); raise(2 * x + 1, mid, hi, l, r, v);
    }
    int query(int l, int r) const { return query(1, 0, n, l, r); }
    int query(int x, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return mx[x];
        int mid = (lo + hi) / 2;
        return max({tag[x], query(2 * x, lo, mid, l, r), query(2 * x + 1, mid, hi, l, r)});
    }
};

// The same with rectangles [r1, r2) x [c1, c2); every number in a node is now a tree.
struct RaiseTree2D {
    int n;
    vector<RaiseTree> mx, tag;

    RaiseTree2D(int n, int m) : n(n), mx(4 * n, RaiseTree(m)), tag(mx) {}
    void raise(int r1, int r2, int c1, int c2, int v) { raise(1, 0, n, r1, r2, c1, c2, v); }
    void raise(int x, int lo, int hi, int r1, int r2, int c1, int c2, int v) {
        if (r2 <= lo || hi <= r1) return;
        mx[x].raise(c1, c2, v);
        if (r1 <= lo && hi <= r2) { tag[x].raise(c1, c2, v); return; }
        int mid = (lo + hi) / 2;
        raise(2 * x, lo, mid, r1, r2, c1, c2, v);
        raise(2 * x + 1, mid, hi, r1, r2, c1, c2, v);
    }
    int query(int r1, int r2, int c1, int c2) const {
        return query(1, 0, n, r1, r2, c1, c2);
    }
    int query(int x, int lo, int hi, int r1, int r2, int c1, int c2) const {
        if (r2 <= lo || hi <= r1) return 0;
        if (r1 <= lo && hi <= r2) return mx[x].query(c1, c2);
        int mid = (lo + hi) / 2;
        return max({tag[x].query(c1, c2), query(2 * x, lo, mid, r1, r2, c1, c2),
                    query(2 * x + 1, mid, hi, r1, r2, c1, c2)});
    }
};
