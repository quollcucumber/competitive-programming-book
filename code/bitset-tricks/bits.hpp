#pragma once
#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;

// A set of numbers in 0..n-1, with n chosen at run time.
struct Bits {
    int n;
    vector<u64> w;  // number i is bit i % 64 of w[i / 64]
    explicit Bits(int n) : n(n), w((n + 63) / 64, 0) {}

    void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    bool test(int i) const { return w[i >> 6] >> (i & 63) & 1; }
    int count() const {
        int c = 0;
        for (u64 x : w) c += __builtin_popcountll(x);
        return c;
    }
    int next(int i) const {  // the smallest element >= i, or n if there is none
        if (i >= n) return n;
        int k = i >> 6;
        u64 x = w[k] & (~0ULL << (i & 63));
        while (x == 0) {
            if (++k == (int)w.size()) return n;
            x = w[k];
        }
        return k * 64 + __builtin_ctzll(x);
    }
    void orShift(int s) {  // add x + s for every element x; sums >= n are dropped; s >= 0
        int q = s >> 6, r = s & 63;
        for (int i = (int)w.size() - 1; i >= q; i--) {  // from the top: w[i - q] is old
            u64 x = w[i - q] << r;
            if (r > 0 && i > q) x |= w[i - q - 1] >> (64 - r);
            w[i] |= x;
        }
        if (n & 63) w.back() &= (1ULL << (n & 63)) - 1;
    }
};
