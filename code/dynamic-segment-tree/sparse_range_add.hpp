#pragma once
#include <bits/stdc++.h>
using namespace std;

// Add v to every position of [l, r), and sum over [l, r). Positions 0..C-1.
struct SparseRangeAdd {
    struct Node { int left = 0, right = 0; long long sum = 0, tag = 0; };
    long long C;
    vector<Node> t{Node(), Node()};

    explicit SparseRangeAdd(long long size) : C(size) {}

    void add(long long l, long long r, long long v) { add(1, 0, C, l, r, v); }
    long long sum(long long l, long long r) const { return sum(1, 0, C, l, r); }

    void add(int x, long long lo, long long hi, long long l, long long r, long long v) {
        l = max(l, lo); r = min(r, hi);
        if (l >= r) return;
        t[x].sum += v * (r - l);                    // r - l positions of this node change
        if (l == lo && r == hi) { t[x].tag += v; return; }
        long long mid = lo + (hi - lo) / 2;
        if (l < mid) { int y = child(x, false); add(y, lo, mid, l, r, v); }
        if (r > mid) { int y = child(x, true); add(y, mid, hi, l, r, v); }
    }

    long long sum(int x, long long lo, long long hi, long long l, long long r) const {
        l = max(l, lo); r = min(r, hi);
        if (!x || l >= r) return 0;
        if (l == lo && r == hi) return t[x].sum;
        long long mid = lo + (hi - lo) / 2;
        return t[x].tag * (r - l)                   // the tag was never pushed down
             + sum(t[x].left, lo, mid, l, r) + sum(t[x].right, mid, hi, l, r);
    }

    int child(int x, bool right) {                  // creates it if it is missing
        int y = right ? t[x].right : t[x].left;
        if (!y) {
            y = t.size();
            t.push_back(Node());
            (right ? t[x].right : t[x].left) = y;
        }
        return y;
    }
};
