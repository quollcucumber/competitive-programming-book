#pragma once
#include <bits/stdc++.h>
using namespace std;

// Set of integers in [0, n), n >= 1. next and prev are strict, -1 if nothing is there.
struct WordTree {
    typedef unsigned long long u64;
    vector<vector<u64>> level;  // bit i of level[d+1] says: word i of level[d] is not 0

    explicit WordTree(int n) {
        do {
            n = (n + 63) / 64;
            level.emplace_back(n, 0);
        } while (n > 1);
    }
    bool contains(int x) const { return level[0][x >> 6] >> (x & 63) & 1; }
    void insert(int x) {
        for (auto& words : level) {
            words[x >> 6] |= 1ULL << (x & 63);
            x >>= 6;
        }
    }
    void erase(int x) {
        for (auto& words : level) {
            words[x >> 6] &= ~(1ULL << (x & 63));
            if (words[x >> 6]) break;   // still in use, so nothing changes above
            x >>= 6;
        }
    }
    int next(int x) const {             // smallest element > x, for 0 <= x < n
        for (size_t d = 0; d < level.size(); d++, x >>= 6) {
            u64 w = level[d][x >> 6] & (~0ULL << (x & 63) << 1);
            if (w == 0) continue;       // nothing to the right in this word: go up
            x = (x >> 6 << 6) + __builtin_ctzll(w);
            while (d > 0) { d--; x = (x << 6) + __builtin_ctzll(level[d][x]); }
            return x;
        }
        return -1;
    }
    int prev(int x) const {             // largest element < x, for 0 <= x < n
        for (size_t d = 0; d < level.size(); d++, x >>= 6) {
            u64 w = level[d][x >> 6] & ((1ULL << (x & 63)) - 1);
            if (w == 0) continue;
            x = (x >> 6 << 6) + 63 - __builtin_clzll(w);
            while (d > 0) { d--; x = (x << 6) + 63 - __builtin_clzll(level[d][x]); }
            return x;
        }
        return -1;
    }
    int first() const { return contains(0) ? 0 : next(0); }
};
