#pragma once
#include <bits/stdc++.h>
using namespace std;

// best[l][r] for gaps 0 <= l < r <= n:
//   best[l][l+1] = 0,
//   best[l][r] = w(l, r) + min over l < m < r of (best[l][m] + best[m][r]).
// w must be >= 0, grow with the interval, and satisfy the quadrangle inequality.
// Returns best[0][n], for n >= 1. Memory: 12 (n+1)^2 bytes.
template <class W>
long long cheapestSplitting(int n, W w) {
    vector<vector<long long>> best(n + 1, vector<long long>(n + 1, 0));
    vector<vector<int>> opt(n + 1, vector<int>(n + 1, 0));
    for (int l = n - 1; l >= 0; l--) {
        opt[l][l + 1] = l;
        for (int r = l + 2; r <= n; r++) {
            best[l][r] = LLONG_MAX;
            for (int m = max(l + 1, opt[l][r - 1]); m <= opt[l + 1][r]; m++) {
                long long value = best[l][m] + best[m][r];
                if (value < best[l][r]) best[l][r] = value, opt[l][r] = m;
            }
            best[l][r] += w(l, r);
        }
    }
    return best[0][n];
}
