#pragma once
#include <bits/stdc++.h>
using namespace std;

// Array a[0..n-1], n >= 1. Intervals are half-open. |values| < INF.
struct ChminSum {
    static constexpr long long INF = 4e18;
    struct Node {
        long long sum, mx, mx2;         // mx2: largest value < mx, or -INF
        int cnt;                        // how many elements are equal to mx
    };
    int n;
    vector<Node> t;

    explicit ChminSum(const vector<long long>& a) : n(a.size()), t(4 * n) {
        build(1, 0, n, a);
    }
    void build(int x, int lo, int hi, const vector<long long>& a) {
        if (hi - lo == 1) { t[x] = {a[lo], a[lo], -INF, 1}; return; }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, a); build(2 * x + 1, mid, hi, a);
        pull(x);
    }
    void pull(int x) {
        const Node &a = t[2 * x], &b = t[2 * x + 1];
        Node& p = t[x];
        p.sum = a.sum + b.sum;
        p.mx = max(a.mx, b.mx);
        p.cnt = (a.mx == p.mx ? a.cnt : 0) + (b.mx == p.mx ? b.cnt : 0);
        p.mx2 = max(a.mx == p.mx ? a.mx2 : a.mx, b.mx == p.mx ? b.mx2 : b.mx);
    }
    void lowerMax(int x, long long v) { // needs mx2 < v; only the maxima change
        if (v >= t[x].mx) return;
        t[x].sum -= (t[x].mx - v) * t[x].cnt;
        t[x].mx = v;
    }
    void push(int x) {                  // a child's maximum may still be too large
        lowerMax(2 * x, t[x].mx);
        lowerMax(2 * x + 1, t[x].mx);
    }

    // a[i] = min(a[i], v) for l <= i < r
    void chmin(int l, int r, long long v) { chmin(1, 0, n, l, r, v); }
    void chmin(int x, int lo, int hi, int l, int r, long long v) {
        if (r <= lo || hi <= l || t[x].mx <= v) return;
        if (l <= lo && hi <= r && t[x].mx2 < v) { lowerMax(x, v); return; }
        push(x);
        int mid = (lo + hi) / 2;
        chmin(2 * x, lo, mid, l, r, v); chmin(2 * x + 1, mid, hi, l, r, v);
        pull(x);
    }

    long long sum(int l, int r) { return sum(1, 0, n, l, r); }
    long long sum(int x, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return t[x].sum;
        push(x);
        int mid = (lo + hi) / 2;
        return sum(2 * x, lo, mid, l, r) + sum(2 * x + 1, mid, hi, l, r);
    }
};
