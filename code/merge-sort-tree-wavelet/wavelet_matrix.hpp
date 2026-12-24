#pragma once
#include <bits/stdc++.h>
using namespace std;

// A fixed sequence of n bits. zeros(i) = number of 0-bits among the first i, in O(1).
struct BitRow {
    vector<uint64_t> word;
    vector<int> ones;                   // ones[j] = number of 1-bits in words 0..j-1

    explicit BitRow(int n = 0) : word(n / 64 + 1), ones(n / 64 + 2) {}
    void setOne(int i) { word[i / 64] |= 1ULL << (i % 64); }
    void finish() {
        for (size_t j = 0; j < word.size(); j++)
            ones[j + 1] = ones[j] + __builtin_popcountll(word[j]);
    }
    bool get(int i) const { return word[i / 64] >> (i % 64) & 1; }
    int zeros(int i) const {
        uint64_t first = word[i / 64] & ((1ULL << (i % 64)) - 1);
        return i - ones[i / 64] - __builtin_popcountll(first);
    }
};

// Static array a[0..n-1] with 0 <= a[i] < 2^B. Ranges are half-open.
struct WaveletMatrix {
    int n, B;
    vector<BitRow> row;                 // row[b] is made from bit b
    vector<int> z;                      // z[b] = number of zeros in row b

    WaveletMatrix(vector<int> a, int bits) : n(a.size()), B(bits), row(B), z(B) {
        for (int b = B - 1; b >= 0; b--) {
            row[b] = BitRow(n);
            for (int i = 0; i < n; i++) if (a[i] >> b & 1) row[b].setOne(i);
            row[b].finish();
            z[b] = row[b].zeros(n);
            stable_partition(a.begin(), a.end(), [&](int v) { return !(v >> b & 1); });
        }
    }

    int kth(int l, int r, int k) const {          // k-th smallest, 0 <= k < r - l
        int v = 0;
        for (int b = B - 1; b >= 0; b--) {
            int l0 = row[b].zeros(l), r0 = row[b].zeros(r);
            if (k < r0 - l0) { l = l0; r = r0; }
            else {
                k -= r0 - l0;
                v |= 1 << b;
                l = z[b] + l - l0;
                r = z[b] + r - r0;
            }
        }
        return v;
    }

    int countLess(int l, int r, int v) const {    // elements < v
        if (v <= 0) return 0;
        if (v >= 1LL << B) return r - l;
        int res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int l0 = row[b].zeros(l), r0 = row[b].zeros(r);
            if (v >> b & 1) {
                res += r0 - l0;                   // these have a 0 where v has a 1
                l = z[b] + l - l0;
                r = z[b] + r - r0;
            } else { l = l0; r = r0; }
        }
        return res;
    }
};
