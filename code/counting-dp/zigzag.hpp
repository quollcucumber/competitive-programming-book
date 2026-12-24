#pragma once
#include <bits/stdc++.h>
using namespace std;

// Permutations of 1..n with p[0] < p[1] > p[2] < p[3] > ..., modulo mod. n >= 1, O(n^2).
long long countZigzag(int n, long long mod) {
    vector<long long> f(1, 1 % mod);  // f[r]: r of the placed elements are below the last
    for (int len = 1; len < n; len++) {
        vector<long long> pre(len + 1, 0), g(len + 1, 0);
        for (int r = 0; r < len; r++) pre[r + 1] = (pre[r] + f[r]) % mod;
        for (int r = 0; r <= len; r++) {
            if (len % 2 == 1) g[r] = pre[r];                      // going up: old rank < r
            else g[r] = (pre[len] - pre[r] + mod) % mod;  // going down: old rank >= r
        }
        f = g;
    }
    return accumulate(f.begin(), f.end(), 0LL) % mod;
}
