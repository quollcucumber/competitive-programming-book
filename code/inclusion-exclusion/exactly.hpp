#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "combinatorics/binomial.hpp"

// chosen[j] = sum over all sets T of j properties of the number of objects having
// every property in T. Returns exact[k] = objects with exactly k properties.
vector<long long> exactlyFromChosen(const Binomial& B, const vector<long long>& chosen) {
    int m = (int)chosen.size() - 1;  // number of properties
    vector<long long> exact(m + 1, 0);
    for (int k = 0; k <= m; k++) {
        for (int j = k; j <= m; j++) {
            long long term = B.choose(j, k) * chosen[j] % MOD;
            exact[k] += (j - k) % 2 ? MOD - term : term;
        }
        exact[k] %= MOD;
    }
    return exact;
}
