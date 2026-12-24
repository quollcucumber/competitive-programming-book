#pragma once
#include <bits/stdc++.h>
using namespace std;

// c[0..n-1] starts at 0 and must be >= 0 at every tick.
// zeros(l, r) = number of pairs (i, tick) with l <= i <= r and c[i] == 0 at that tick.
class ZeroTime {
    int n;
    vector<int> mn, cnt, tag;        // minimum, how many positions reach it, pending add
    vector<long long> hist, time;    // answer for the range; pending ticks for the minima

    void applyAdd(int v, int x) { mn[v] += x; tag[v] += x; }
    void applyTime(int v, long long t) { hist[v] += t * cnt[v]; time[v] += t; }
    void push(int v) {
        for (int c : {2 * v, 2 * v + 1}) applyAdd(c, tag[v]);
        tag[v] = 0;
        int best = min(mn[2 * v], mn[2 * v + 1]);
        for (int c : {2 * v, 2 * v + 1})
            if (mn[c] == best) applyTime(c, time[v]);  // the other child had no minima
        time[v] = 0;
    }
    void pull(int v) {
        mn[v] = min(mn[2 * v], mn[2 * v + 1]);
        cnt[v] = (mn[2 * v] == mn[v] ? cnt[2 * v] : 0);
        cnt[v] += (mn[2 * v + 1] == mn[v] ? cnt[2 * v + 1] : 0);
        hist[v] = hist[2 * v] + hist[2 * v + 1];
    }
    void add(int v, int lo, int hi, int l, int r, int x) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { applyAdd(v, x); return; }
        int mid = (lo + hi) / 2;
        push(v);
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid + 1, hi, l, r, x);
        pull(v);
    }
    long long zeros(int v, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return hist[v];
        int mid = (lo + hi) / 2;
        push(v);
        return zeros(2 * v, lo, mid, l, r) + zeros(2 * v + 1, mid + 1, hi, l, r);
    }
public:
    ZeroTime(int size) : n(size), mn(4 * n, 0), cnt(4 * n, 0), tag(4 * n, 0),
                         hist(4 * n, 0), time(4 * n, 0) {
        function<void(int, int, int)> build = [&](int v, int lo, int hi) {
            cnt[v] = hi - lo + 1;
            if (lo == hi) return;
            int mid = (lo + hi) / 2;
            build(2 * v, lo, mid), build(2 * v + 1, mid + 1, hi);
        };
        build(1, 0, n - 1);
    }
    void add(int l, int r, int x) { add(1, 0, n - 1, l, r, x); }
    void tick() { if (mn[1] == 0) applyTime(1, 1); }
    long long zeros(int l, int r) { return zeros(1, 0, n - 1, l, r); }
};
