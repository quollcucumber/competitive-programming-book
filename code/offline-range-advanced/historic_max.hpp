#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range add, range maximum now, and range maximum over all times so far.
class HistoricMax {
    using ll = long long;
    struct Tag { ll add = 0, peak = 0; };  // total added, and its largest value on the way
    int n;
    vector<ll> now, best;
    vector<Tag> tag;

    void apply(int v, Tag t) {
        best[v] = max(best[v], now[v] + t.peak);
        now[v] += t.add;
        tag[v].peak = max(tag[v].peak, tag[v].add + t.peak);
        tag[v].add += t.add;
    }
    void push(int v) {
        apply(2 * v, tag[v]);
        apply(2 * v + 1, tag[v]);
        tag[v] = Tag();
    }
    void add(int v, int lo, int hi, int l, int r, ll x) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(v, {x, max(x, 0LL)}); return; }
        int mid = (lo + hi) / 2;
        push(v);
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid + 1, hi, l, r, x);
        now[v] = max(now[2 * v], now[2 * v + 1]);
        best[v] = max(best[2 * v], best[2 * v + 1]);
    }
    pair<ll, ll> query(int v, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return {LLONG_MIN, LLONG_MIN};
        if (l <= lo && hi <= r) return {now[v], best[v]};
        int mid = (lo + hi) / 2;
        push(v);
        auto a = query(2 * v, lo, mid, l, r), b = query(2 * v + 1, mid + 1, hi, l, r);
        return {max(a.first, b.first), max(a.second, b.second)};
    }
public:
    HistoricMax(int size) : n(size), now(4 * n, 0), best(4 * n, 0), tag(4 * n) {}
    void add(int l, int r, ll x) { add(1, 0, n - 1, l, r, x); }
    pair<ll, ll> query(int l, int r) { return query(1, 0, n - 1, l, r); }   // {now, ever}
};
