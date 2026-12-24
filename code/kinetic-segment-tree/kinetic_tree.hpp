#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "kinetic-segment-tree/duel.hpp"

// Lines a * t + b at positions 0..n-1, n >= 1. The time only moves forward, from 0.
struct KineticTree {
    struct Line { long long a, b; };
    struct Node { Line best; long long next = NEVER; };    // next: first change below
    int n;
    long long now = 0;
    vector<Node> t;

    explicit KineticTree(const vector<Line>& f) : n(f.size()), t(4 * n) {
        build(1, 0, n, f);
    }
    Mover at(Line f) const { return {f.a, f.a * now + f.b}; }

    void build(int x, int lo, int hi, const vector<Line>& f) {
        if (hi - lo == 1) { t[x].best = f[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * x, lo, mid, f); build(2 * x + 1, mid, hi, f);
        pull(x);
    }
    void pull(int x) {
        const Node &l = t[2 * x], &r = t[2 * x + 1];
        long long wait = NEVER;
        Mover m = duel(at(l.best), at(r.best), wait);
        t[x].best = {m.a, m.v - m.a * now};
        t[x].next = min({l.next, r.next, wait == NEVER ? NEVER : now + wait});
    }
    void advance(long long time) { now = time; repair(1); }
    void repair(int x) {
        if (t[x].next > now) return;      // no winner below has changed
        repair(2 * x); repair(2 * x + 1);
        pull(x);
    }
    void set(int i, Line f) { set(1, 0, n, i, f); }
    void set(int x, int lo, int hi, int i, Line f) {
        if (hi - lo == 1) { t[x].best = f; return; }
        int mid = (lo + hi) / 2;
        if (i < mid) set(2 * x, lo, mid, i, f); else set(2 * x + 1, mid, hi, i, f);
        pull(x);
    }
    // maximum over positions l..r-1 at the current time
    long long query(int l, int r) const { return query(1, 0, n, l, r); }
    long long query(int x, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return LLONG_MIN;
        if (l <= lo && hi <= r) return at(t[x].best).v;
        int mid = (lo + hi) / 2;
        return max(query(2 * x, lo, mid, l, r), query(2 * x + 1, mid, hi, l, r));
    }
};
