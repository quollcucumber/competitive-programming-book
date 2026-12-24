#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fewest colours for a proper colouring, O(2^n n). adj[v] is a bitmask, no loops, n <= 22.
int chromaticNumber(const vector<int>& adj) {
    int n = adj.size(), full = 1 << n;
    if (n == 0) return 0;
    const long long P = 1'000'000'007;
    vector<int> sets(full, 1), power(full);  // sets[S]: independent subsets of S
    for (int S = 1; S < full; S++) {
        int v = __builtin_ctz(S), rest = S & (S - 1);
        sets[S] = (sets[rest] + sets[rest & ~adj[v]]) % P;  // without v, with v
    }
    for (int S = 0; S < full; S++) power[S] = (n - __builtin_popcount(S)) % 2 ? P - 1 : 1;
    for (int k = 1; ; k++) {                 // power[S] = sign * sets[S]^k
        long long covers = 0;
        for (int S = 0; S < full; S++) {
            power[S] = (long long)power[S] * sets[S] % P;
            covers += power[S];
        }
        if (covers % P) return k;
    }
}
