#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions 0..n-1. gap[l] starts at 0 and never becomes negative on [0, r]. Supports range
// add and "smallest l with gap[l] == 0", which is enough for the sweep over right ends.
struct LeftmostZero {
    int n;
    vector<int> mn, tag;          // mn[v]: minimum in v's range, tag[v] already included
    LeftmostZero(int size) : n(size), mn(4 * size, 0), tag(4 * size, 0) {}
    void add(int v, int lo, int hi, int l, int r, int x) {     // add x on [l, r]
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { mn[v] += x; tag[v] += x; return; }
        int mid = (lo + hi) / 2;
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid + 1, hi, l, r, x);
        mn[v] = min(mn[2 * v], mn[2 * v + 1]) + tag[v];
    }
    void add(int l, int r, int x) { if (l <= r) add(1, 0, n - 1, l, r, x); }
    int leftmost() const {        // the minimum over everything must be 0
        int v = 1, lo = 0, hi = n - 1, need = 0;
        while (lo < hi) {
            need -= tag[v];       // value that a zero has below this node
            int mid = (lo + hi) / 2;
            if (mn[2 * v] == need) v = 2 * v, hi = mid;
            else v = 2 * v + 1, lo = mid + 1;
        }
        return lo;
    }
};
