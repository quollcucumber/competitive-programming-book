#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "inverse.hpp"

// p[i][j] = probability (mod a prime) of moving from i to j. Expected number of moves
// from every state until a state with stop[i] = true is reached. A stop state must be
// reachable from every state. O(n^3). Returns {} if the system is singular modulo mod.
vector<long long> hittingTimes(const vector<vector<long long>>& p,
                               const vector<bool>& stop, long long mod) {
    int n = p.size();
    vector<vector<long long>> a(n, vector<long long>(n + 1, 0));
    for (int i = 0; i < n; i++) {
        a[i][i] = 1;
        if (stop[i]) continue;                               // the equation E_i = 0
        for (int j = 0; j < n; j++) a[i][j] = (a[i][j] - p[i][j] + mod) % mod;
        a[i][n] = 1;                                         // E_i - sum p_ij E_j = 1
    }
    for (int c = 0; c < n; c++) {
        int r = c;
        while (r < n && a[r][c] == 0) r++;
        if (r == n) return {};
        swap(a[r], a[c]);
        long long inv = inverse(a[c][c], mod);
        for (auto& x : a[c]) x = x * inv % mod;
        for (int i = 0; i < n; i++) {
            if (i == c || a[i][c] == 0) continue;
            long long times = mod - a[i][c];
            for (int j = c; j <= n; j++) a[i][j] = (a[i][j] + times * a[c][j]) % mod;
        }
    }
    vector<long long> e(n);
    for (int i = 0; i < n; i++) e[i] = a[i][n];
    return e;
}
