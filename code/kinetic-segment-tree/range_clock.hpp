#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "kinetic-segment-tree/duel.hpp"

// Position i has a fixed slope a[i] and a value v[i]. n >= 1.
struct RangeClock {
    struct Node { Mover best; long long wait = NEVER, x = 0, c = 0; };   // x, c: lazy
    int n;
    vector<Node> t;

    explicit RangeClock(const vector<Mover>& f) : n(f.size()), t(4 * n) {
        build(1, 0, n, f);
    }
    void build(int x, int lo, int hi, const vector<Mover>& f) {
        if (hi - lo == 1) { t[x].best = f[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, f); build(2 * x + 1, mid, hi, f);
        pull(x);
    }
    void pull(int x) {
        t[x].wait = min(t[2 * x].wait, t[2 * x + 1].wait);
        t[x].best = duel(t[2 * x].best, t[2 * x + 1].best, t[x].wait);
    }
    void apply(int x, long long dx, long long dc) {        // needs dx < wait
        Node& p = t[x];
        p.best.v += p.best.a * dx + dc;
        if (p.wait != NEVER) p.wait -= dx;
        p.x += dx; p.c += dc;
    }
    void push(int x) {
        for (int y : {2 * x, 2 * x + 1}) apply(y, t[x].x, t[x].c);
        t[x].x = t[x].c = 0;
    }
    // v[i] += a[i] * dx + dc for l <= i < r. Needs dx >= 0; dc may be negative.
    void advance(int l, int r, long long dx, long long dc) {
        advance(1, 0, n, l, r, dx, dc);
    }
    void advance(int x, int lo, int hi, int l, int r, long long dx, long long dc) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r && dx < t[x].wait) { apply(x, dx, dc); return; }
        push(x);
        int mid = (lo + hi) / 2;
        advance(2 * x, lo, mid, l, r, dx, dc); advance(2 * x + 1, mid, hi, l, r, dx, dc);
        pull(x);
    }
    long long query(int l, int r) { return query(1, 0, n, l, r); }         // maximum
    long long query(int x, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return LLONG_MIN;
        if (l <= lo && hi <= r) return t[x].best.v;
        push(x);
        int mid = (lo + hi) / 2;
        return max(query(2 * x, lo, mid, l, r), query(2 * x + 1, mid, hi, l, r));
    }
};
