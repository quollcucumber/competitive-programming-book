#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[l] = number of words of length n over 0..k-1 whose longest common subsequence
// with t has length exactly l, modulo mod. O(2^|t| * k * (n + |t|)).
vector<long long> countByLcs(const vector<int>& t, int k, int n, long long mod) {
    int m = t.size();
    // Bit j of a mask = L[j + 1] - L[j], where L[j] = LCS of the word and t[0..j-1].
    vector<vector<int>> next(1 << m, vector<int>(k));
    for (int mask = 0; mask < 1 << m; mask++) for (int c = 0; c < k; c++) {
        int old = 0, now = 0, to = 0;           // old = L[j], now = new L[j]
        for (int j = 0; j < m; j++) {
            int oldNext = old + (mask >> j & 1);
            int nowNext = max(oldNext, now);
            if (t[j] == c) nowNext = max(nowNext, old + 1);
            to |= (nowNext - now) << j;
            old = oldNext, now = nowNext;
        }
        next[mask][c] = to;
    }
    vector<long long> f(1 << m, 0), result(m + 1, 0);
    f[0] = 1 % mod;
    for (int i = 0; i < n; i++) {
        vector<long long> g(1 << m, 0);
        for (int s = 0; s < 1 << m; s++) if (f[s])
            for (int to : next[s]) g[to] = (g[to] + f[s]) % mod;
        swap(f, g);
    }
    for (int s = 0; s < 1 << m; s++) {
        long long& r = result[__builtin_popcount(s)];
        r = (r + f[s]) % mod;
    }
    return result;
}
