#pragma once
#include <bits/stdc++.h>
using namespace std;

// ans[k] = permutations of 1..n with exactly k peaks, modulo mod. n >= 1, O(n^3).
// A peak is a position with a smaller neighbour on both sides.
vector<long long> countByPeaks(int n, long long mod) {
    // f[j][m]: the values so far form j blocks and there have been m merges.
    vector<vector<long long>> f(n + 2, vector<long long>(n + 2, 0));
    f[0][0] = 1 % mod;
    for (int x = 1; x <= n; x++) {
        vector<vector<long long>> g(n + 2, vector<long long>(n + 2, 0));
        for (int j = 0; j < x; j++) for (int m = 0; j + m < x; m++) {
            long long w = f[j][m];
            if (w == 0) continue;
            g[j + 1][m] = (g[j + 1][m] + w * (j + 1)) % mod;      // x starts a new block
            g[j][m] = (g[j][m] + w * 2 * j) % mod;  // x goes on an end of a block
            if (j >= 2)                                           // x merges two blocks
                g[j - 1][m + 1] = (g[j - 1][m + 1] + w * (j - 1)) % mod;
        }
        swap(f, g);
    }
    return vector<long long>(f[1].begin(), f[1].begin() + n);
}
