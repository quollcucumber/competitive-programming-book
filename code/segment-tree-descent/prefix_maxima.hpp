#pragma once
#include <bits/stdc++.h>
using namespace std;

// Point assignment; counts positions of a range that are larger than everything
// before them in that range. All values must be greater than LLONG_MIN.
struct PrefixMaxima {
    int n;
    vector<long long> mx;
    vector<int> cnt;  // number of prefix maxima inside the node, taken alone
    explicit PrefixMaxima(const vector<long long>& a)
        : n(a.size()), mx(4 * a.size() + 4), cnt(4 * a.size() + 4) {
        if (n > 0) build(1, 0, n, a);
    }
    // Prefix maxima of node v that are also > h.
    int above(int v, int lo, int hi, long long h) const {
        if (mx[v] <= h) return 0;
        if (hi - lo == 1) return 1;
        int mid = (lo + hi) / 2;
        if (mx[2 * v] <= h) return above(2 * v + 1, mid, hi, h);  // left is all hidden
        int fromRight = cnt[v] - cnt[2 * v];                      // not affected by h
        return above(2 * v, lo, mid, h) + fromRight;
    }
    void pull(int v, int mid, int hi) {
        mx[v] = max(mx[2 * v], mx[2 * v + 1]);
        cnt[v] = cnt[2 * v] + above(2 * v + 1, mid, hi, mx[2 * v]);
    }
    void build(int v, int lo, int hi, const vector<long long>& a) {
        if (hi - lo == 1) { mx[v] = a[lo]; cnt[v] = 1; return; }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, a);
        build(2 * v + 1, mid, hi, a);
        pull(v, mid, hi);
    }
    void set(int v, int lo, int hi, int pos, long long x) {
        if (hi - lo == 1) { mx[v] = x; return; }
        int mid = (lo + hi) / 2;
        if (pos < mid) set(2 * v, lo, mid, pos, x);
        else set(2 * v + 1, mid, hi, pos, x);
        pull(v, mid, hi);
    }
    // h is the largest value seen so far in the query; it grows from left to right.
    int count(int v, int lo, int hi, int l, int r, long long& h) const {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) {
            int res = above(v, lo, hi, h);
            h = max(h, mx[v]);
            return res;
        }
        int mid = (lo + hi) / 2;
        int left = count(2 * v, lo, mid, l, r, h);
        return left + count(2 * v + 1, mid, hi, l, r, h);
    }
    void set(int pos, long long x) { set(1, 0, n, pos, x); }
    int count(int l, int r) const {
        long long h = LLONG_MIN;
        return l < r ? count(1, 0, n, l, r, h) : 0;
    }
};
