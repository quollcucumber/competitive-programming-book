#pragma once
#include <bits/stdc++.h>
using namespace std;

// An array a[0..n-1], first all 0, and h[i] = the sum of a[i] over all ticks so far.
class HistorySum {
    using ll = long long;
    struct Tag { ll add = 0, ticks = 0, extra = 0; };  // see the text for the meaning
    int n;
    vector<ll> sum, hist;
    vector<Tag> tag;

    void apply(int v, ll len, const Tag& t) {
        hist[v] += t.ticks * sum[v] + t.extra * len;   // uses the old sum
        sum[v] += t.add * len;
        Tag& old = tag[v];
        old.extra += t.extra + t.ticks * old.add;      // first old, then t
        old.ticks += t.ticks;
        old.add += t.add;
    }
    void push(int v, int lo, int mid, int hi) {
        apply(2 * v, mid - lo + 1, tag[v]);
        apply(2 * v + 1, hi - mid, tag[v]);
        tag[v] = Tag();
    }
    void add(int v, int lo, int hi, int l, int r, ll x) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(v, hi - lo + 1, {x, 0, 0}); return; }
        int mid = (lo + hi) / 2;
        push(v, lo, mid, hi);
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid + 1, hi, l, r, x);
        sum[v] = sum[2 * v] + sum[2 * v + 1];
        hist[v] = hist[2 * v] + hist[2 * v + 1];
    }
    ll query(int v, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return hist[v];
        int mid = (lo + hi) / 2;
        push(v, lo, mid, hi);
        return query(2 * v, lo, mid, l, r) + query(2 * v + 1, mid + 1, hi, l, r);
    }
public:
    HistorySum(int size) : n(size), sum(4 * n, 0), hist(4 * n, 0), tag(4 * n) {}
    void add(int l, int r, ll x) { add(1, 0, n - 1, l, r, x); }   // a[l..r] += x
    void tick() { apply(1, n, {0, 1, 0}); }                       // h[i] += a[i] for all i
    ll query(int l, int r) { return query(1, 0, n - 1, l, r); }   // h[l] + ... + h[r]
};
