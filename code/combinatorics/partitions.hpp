#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "combinatorics/binomial.hpp"

// S[n][k] = ways to split n labelled items into k non-empty unlabelled groups.
vector<vector<long long>> stirlingSecond(int maxN) {
    vector<vector<long long>> S(maxN + 1, vector<long long>(maxN + 1, 0));
    S[0][0] = 1;
    for (int n = 1; n <= maxN; n++)
        for (int k = 1; k <= n; k++)
            S[n][k] = (S[n - 1][k - 1] + k * S[n - 1][k]) % MOD;
    return S;
}

// c[n][k] = permutations of n items that have exactly k cycles.
vector<vector<long long>> stirlingFirst(int maxN) {
    vector<vector<long long>> c(maxN + 1, vector<long long>(maxN + 1, 0));
    c[0][0] = 1;
    for (int n = 1; n <= maxN; n++)
        for (int k = 1; k <= n; k++)
            c[n][k] = (c[n - 1][k - 1] + (n - 1) * c[n - 1][k]) % MOD;
    return c;
}

// D[n] = permutations of n items with no item in its own place.
vector<long long> derangements(int maxN) {
    vector<long long> D(maxN + 1, 0);
    D[0] = 1;  // the empty permutation; D[1] stays 0
    for (int n = 2; n <= maxN; n++) D[n] = (n - 1) * (D[n - 1] + D[n - 2]) % MOD;
    return D;
}
