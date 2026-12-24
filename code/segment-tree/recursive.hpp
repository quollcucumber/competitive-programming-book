#pragma once
#include <bits/stdc++.h>
using namespace std;

// Point assignment, range sum. Node v covers [lo, hi); its children are 2v and 2v + 1.
struct SumTree {
    int n;
    vector<long long> t;
    explicit SumTree(const vector<long long>& a) : n(a.size()), t(4 * a.size() + 4, 0) {
        if (n > 0) build(1, 0, n, a);
    }
    void build(int v, int lo, int hi, const vector<long long>& a) {
        if (hi - lo == 1) { t[v] = a[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, a);
        build(2 * v + 1, mid, hi, a);
        t[v] = t[2 * v] + t[2 * v + 1];
    }
    void set(int v, int lo, int hi, int pos, long long x) {
        if (hi - lo == 1) { t[v] = x; return; }
        int mid = (lo + hi) / 2;
        if (pos < mid) set(2 * v, lo, mid, pos, x);
        else set(2 * v + 1, mid, hi, pos, x);
        t[v] = t[2 * v] + t[2 * v + 1];
    }
    long long sum(int v, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return 0;     // no overlap
        if (l <= lo && hi <= r) return t[v];  // completely inside the query
        int mid = (lo + hi) / 2;
        return sum(2 * v, lo, mid, l, r) + sum(2 * v + 1, mid, hi, l, r);
    }
    void set(int pos, long long x) { set(1, 0, n, pos, x); }
    long long sum(int l, int r) const { return l < r ? sum(1, 0, n, l, r) : 0; }
};
