#pragma once
#include <bits/stdc++.h>
using namespace std;

// chmin, chmax, add and sum on a[0..n-1], n >= 1. Intervals are half-open.
struct Beats {
    static constexpr long long INF = 4e18;
    struct Node {
        long long sum, add = 0;         // add: still to be added to both children
        long long mx, mx2, mn, mn2;     // mx2 = -INF or mn2 = INF: no second value
        int cmx, cmn, len;
    };
    int n;
    vector<Node> t;

    explicit Beats(const vector<long long>& a) : n(a.size()), t(4 * n) {
        build(1, 0, n, a);
    }
    void build(int x, int lo, int hi, const vector<long long>& a) {
        t[x].len = hi - lo;
        if (hi - lo == 1) {
            t[x].sum = t[x].mx = t[x].mn = a[lo];
            t[x].mx2 = -INF; t[x].mn2 = INF;
            t[x].cmx = t[x].cmn = 1;
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, a); build(2 * x + 1, mid, hi, a);
        pull(x);
    }
    void pull(int x) {
        const Node &a = t[2 * x], &b = t[2 * x + 1];
        Node& p = t[x];
        p.sum = a.sum + b.sum;
        p.mx = max(a.mx, b.mx);
        p.cmx = (a.mx == p.mx ? a.cmx : 0) + (b.mx == p.mx ? b.cmx : 0);
        p.mx2 = max(a.mx == p.mx ? a.mx2 : a.mx, b.mx == p.mx ? b.mx2 : b.mx);
        p.mn = min(a.mn, b.mn);
        p.cmn = (a.mn == p.mn ? a.cmn : 0) + (b.mn == p.mn ? b.cmn : 0);
        p.mn2 = min(a.mn == p.mn ? a.mn2 : a.mn, b.mn == p.mn ? b.mn2 : b.mn);
    }
    void addAll(int x, long long v) {
        Node& p = t[x];
        p.sum += v * p.len; p.add += v;
        p.mx += v; p.mn += v;
        if (p.mx2 != -INF) p.mx2 += v;
        if (p.mn2 != INF) p.mn2 += v;
    }
    void lowerMax(int x, long long v) { // needs mx2 < v
        Node& p = t[x];
        if (v >= p.mx) return;
        p.sum -= (p.mx - v) * p.cmx;
        if (p.mn == p.mx) p.mn = v;     // one distinct value: it is also the minimum
        else if (p.mn2 == p.mx) p.mn2 = v;        // two distinct values
        p.mx = v;
    }
    void raiseMin(int x, long long v) { // needs mn2 > v
        Node& p = t[x];
        if (v <= p.mn) return;
        p.sum += (v - p.mn) * p.cmn;
        if (p.mx == p.mn) p.mx = v;
        else if (p.mx2 == p.mn) p.mx2 = v;
        p.mn = v;
    }
    void push(int x) {
        for (int c : {2 * x, 2 * x + 1}) {
            addAll(c, t[x].add);        // first the addition, then the limits
            lowerMax(c, t[x].mx);
            raiseMin(c, t[x].mn);
        }
        t[x].add = 0;
    }

    enum Op { CHMIN, CHMAX, ADD };
    void update(Op op, int l, int r, long long v) { update(1, 0, n, op, l, r, v); }
    void update(int x, int lo, int hi, Op op, int l, int r, long long v) {
        if (r <= lo || hi <= l) return;
        if (op == CHMIN && t[x].mx <= v) return;
        if (op == CHMAX && t[x].mn >= v) return;
        if (l <= lo && hi <= r) {
            if (op == ADD) { addAll(x, v); return; }
            if (op == CHMIN && t[x].mx2 < v) { lowerMax(x, v); return; }
            if (op == CHMAX && t[x].mn2 > v) { raiseMin(x, v); return; }
        }
        push(x);
        int mid = (lo + hi) / 2;
        update(2 * x, lo, mid, op, l, r, v); update(2 * x + 1, mid, hi, op, l, r, v);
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
