#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range add, range sum. Node v covers [lo, hi).
struct AddSumTree {
    int n;
    vector<long long> s, tag;  // tag[v]: already counted in s[v], owed to the children
    explicit AddSumTree(int n) : n(n), s(4 * n + 4, 0), tag(4 * n + 4, 0) {}
    void apply(int v, int len, long long x) {  // add x to all len elements of v
        s[v] += x * len;
        tag[v] += x;
    }
    void push(int v, int lo, int mid, int hi) {
        apply(2 * v, mid - lo, tag[v]);
        apply(2 * v + 1, hi - mid, tag[v]);
        tag[v] = 0;
    }
    void add(int v, int lo, int hi, int l, int r, long long x) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { apply(v, hi - lo, x); return; }
        int mid = (lo + hi) / 2;
        push(v, lo, mid, hi);
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid, hi, l, r, x);
        s[v] = s[2 * v] + s[2 * v + 1];
    }
    long long sum(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return s[v];
        int mid = (lo + hi) / 2;
        push(v, lo, mid, hi);
        return sum(2 * v, lo, mid, l, r) + sum(2 * v + 1, mid, hi, l, r);
    }
    void add(int l, int r, long long x) { if (l < r) add(1, 0, n, l, r, x); }
    long long sum(int l, int r) { return l < r ? sum(1, 0, n, l, r) : 0; }
};
