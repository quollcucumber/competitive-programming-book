#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions 0..n-1. A version is the index of a root in t. Old versions never change.
struct PersistentSum {
    struct Node { int left = 0, right = 0; long long sum = 0; };
    int n;
    vector<Node> t;

    explicit PersistentSum(int size) : n(size) {}

    int make(Node node) { t.push_back(node); return (int)t.size() - 1; }
    int join(int l, int r) { return make({l, r, t[l].sum + t[r].sum}); }

    // The first version, holding a[0..n-1]. Needs n >= 1.
    int build(const vector<long long>& a) { return build(a, 0, n); }
    int build(const vector<long long>& a, int lo, int hi) {
        if (hi - lo == 1) return make({0, 0, a[lo]});
        int mid = (lo + hi) / 2;
        int l = build(a, lo, mid), r = build(a, mid, hi);
        return join(l, r);
    }

    // Returns a new version equal to version x except that a[pos] = v.
    int set(int x, int pos, long long v) { return set(x, 0, n, pos, v); }
    int set(int x, int lo, int hi, int pos, long long v) {
        if (hi - lo == 1) return make({0, 0, v});
        int mid = (lo + hi) / 2, l = t[x].left, r = t[x].right;
        if (pos < mid) l = set(l, lo, mid, pos, v);
        else r = set(r, mid, hi, pos, v);
        return join(l, r);              // a new node; t[x] is left alone
    }

    // Sum of positions [l, r) in version x.
    long long sum(int x, int l, int r) const { return sum(x, 0, n, l, r); }
    long long sum(int x, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return t[x].sum;
        int mid = (lo + hi) / 2;
        return sum(t[x].left, lo, mid, l, r) + sum(t[x].right, mid, hi, l, r);
    }
};
