#pragma once
#include <bits/stdc++.h>
using namespace std;

struct FirstFinder {
    int n;
    vector<long long> mx;  // node v covers [lo, hi), mx[v] is its largest value
    explicit FirstFinder(const vector<long long>& a)
        : n(a.size()), mx(4 * a.size() + 4, LLONG_MIN) {
        for (int i = 0; i < n; i++) set(i, a[i]);
    }
    void set(int pos, long long x) { set(1, 0, n, pos, x); }
    // Smallest position p >= l with a[p] >= x, or -1.
    int first(int l, long long x) const { return n ? first(1, 0, n, l, x) : -1; }

    void set(int v, int lo, int hi, int pos, long long x) {
        if (hi - lo == 1) { mx[v] = x; return; }
        int mid = (lo + hi) / 2;
        if (pos < mid) set(2 * v, lo, mid, pos, x);
        else set(2 * v + 1, mid, hi, pos, x);
        mx[v] = max(mx[2 * v], mx[2 * v + 1]);
    }
    int first(int v, int lo, int hi, int l, long long x) const {
        if (hi <= l || mx[v] < x) return -1;  // nothing usable in this node
        if (hi - lo == 1) return lo;
        int mid = (lo + hi) / 2;
        int p = first(2 * v, lo, mid, l, x);  // the left half has priority
        return p != -1 ? p : first(2 * v + 1, mid, hi, l, x);
    }
};
