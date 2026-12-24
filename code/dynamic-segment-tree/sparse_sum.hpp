#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions 0..C-1, all values start at 0. Intervals are half-open: [lo, hi).
struct SparseSum {
    struct Node { int left = 0, right = 0; long long sum = 0; };
    long long C;
    vector<Node> t{Node(), Node()};           // t[0] means "missing", t[1] is the root

    explicit SparseSum(long long size) : C(size) {}

    void add(long long pos, long long v) {    // needs 0 <= pos < C
        long long lo = 0, hi = C;
        int x = 1;
        while (true) {
            t[x].sum += v;
            if (hi - lo == 1) return;
            long long mid = lo + (hi - lo) / 2;
            bool goRight = pos >= mid;
            int next = goRight ? t[x].right : t[x].left;
            if (!next) {
                next = t.size();
                t.push_back(Node());          // may move t, so hold no references here
                (goRight ? t[x].right : t[x].left) = next;
            }
            (goRight ? lo : hi) = mid;
            x = next;
        }
    }

    long long sum(long long l, long long r) const { return sum(1, 0, C, l, r); }

    long long sum(int x, long long lo, long long hi, long long l, long long r) const {
        if (!x || r <= lo || hi <= l) return 0;     // missing, or outside [l, r)
        if (l <= lo && hi <= r) return t[x].sum;
        long long mid = lo + (hi - lo) / 2;
        return sum(t[x].left, lo, mid, l, r) + sum(t[x].right, mid, hi, l, r);
    }
};
