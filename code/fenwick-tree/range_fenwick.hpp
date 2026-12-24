#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "fenwick-tree/fenwick.hpp"

// Range add, range sum. Positions 0-based, ranges half-open.
struct RangeFenwick {
    Fenwick d, kd;  // over the differences d[k], and over k * d[k]
    explicit RangeFenwick(int n) : d(n), kd(n) {}
    void addFrom(int k, long long x) {  // add x to a[k], a[k + 1], ..., a[n - 1]
        if (k >= d.n) return;
        d.add(k, x);
        kd.add(k, x * k);
    }
    void add(int l, int r, long long x) {  // a[i] += x for l <= i < r
        addFrom(l, x);
        addFrom(r, -x);
    }
    long long prefix(int cnt) const { return cnt * d.prefix(cnt) - kd.prefix(cnt); }
    long long sum(int l, int r) const { return prefix(r) - prefix(l); }
    long long get(int i) const { return d.prefix(i + 1); }  // the value a[i]
};
