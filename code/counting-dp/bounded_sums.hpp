#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of ways to choose integers 0 <= x[i] <= cap[i] with total exactly K, modulo mod.
// O(n K) time.
long long countBoundedSums(const vector<int>& cap, int K, long long mod) {
    vector<long long> f(K + 1, 0), pre(K + 2, 0);
    f[0] = 1 % mod;
    for (int c : cap) {
        for (int s = 0; s <= K; s++) pre[s + 1] = (pre[s] + f[s]) % mod;
        for (int s = 0; s <= K; s++) {
            int lo = max(0, s - c);              // f[s] = old f[lo] + ... + old f[s]
            f[s] = (pre[s + 1] - pre[lo] + mod) % mod;
        }
    }
    return f[K];
}
