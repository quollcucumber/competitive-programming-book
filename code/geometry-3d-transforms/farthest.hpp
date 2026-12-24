#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest Manhattan distance between two of the points, in K dimensions. O(2^K * K * n).
template <size_t K>
long long farthestManhattan(const vector<array<long long, K>>& p) {
    long long best = 0;
    for (int signs = 0; signs < 1 << K; signs++) {
        long long lo = LLONG_MAX, hi = LLONG_MIN;
        for (auto& a : p) {
            long long s = 0;
            for (size_t i = 0; i < K; i++) s += signs >> i & 1 ? a[i] : -a[i];
            lo = min(lo, s), hi = max(hi, s);
        }
        if (!p.empty()) best = max(best, hi - lo);
    }
    return best;
}
