#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "kinetic-segment-tree/duel.hpp"

// Array a[0..n-1], n >= 1. Add x >= 0 to a range; largest sum of a non-empty subarray.
struct GrowingSubarray {
    struct Node { Mover sum, pre, suf, best; long long wait = NEVER, x = 0; };
    int n;
    vector<Node> t;

    explicit GrowingSubarray(const vector<long long>& a) : n(a.size()), t(4 * n) {
        build(1, 0, n, a);
    }
    void build(int x, int lo, int hi, const vector<long long>& a) {
        if (hi - lo == 1) {
            Mover m{1, a[lo]};            // the slope is the number of elements
            t[x] = {m, m, m, m};
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, a); build(2 * x + 1, mid, hi, a);
        t[x] = join(t[2 * x], t[2 * x + 1]);
    }
    static Node join(const Node& l, const Node& r) {
        Node p;
        p.wait = min(l.wait, r.wait);
        p.sum = l.sum + r.sum;
        p.pre = duel(l.pre, l.sum + r.pre, p.wait);
        p.suf = duel(r.suf, r.sum + l.suf, p.wait);
        p.best = duel(duel(l.best, r.best, p.wait), l.suf + r.pre, p.wait);
        return p;
    }
    void apply(int x, long long d) {      // needs d < wait
        Node& p = t[x];
        for (Mover* m : {&p.sum, &p.pre, &p.suf, &p.best}) m->v += m->a * d;
        if (p.wait != NEVER) p.wait -= d;
        p.x += d;
    }
    void push(int x) { apply(2 * x, t[x].x); apply(2 * x + 1, t[x].x); t[x].x = 0; }

    void add(int l, int r, long long d) { add(1, 0, n, l, r, d); }
    void add(int x, int lo, int hi, int l, int r, long long d) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r && d < t[x].wait) { apply(x, d); return; }
        push(x);
        int mid = (lo + hi) / 2;
        add(2 * x, lo, mid, l, r, d); add(2 * x + 1, mid, hi, l, r, d);
        t[x] = join(t[2 * x], t[2 * x + 1]);
    }
    long long query(int l, int r) { return query(1, 0, n, l, r).best.v; }  // l < r
    Node query(int x, int lo, int hi, int l, int r) {
        if (l <= lo && hi <= r) return t[x];
        push(x);
        int mid = (lo + hi) / 2;
        if (r <= mid) return query(2 * x, lo, mid, l, r);
        if (l >= mid) return query(2 * x + 1, mid, hi, l, r);
        return join(query(2 * x, lo, mid, l, r), query(2 * x + 1, mid, hi, l, r));
    }
};
