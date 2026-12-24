#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "monotone-queue-smawk/smawk.hpp"

// c[k] = min over i + j = k of a[i] + b[j], for k = 0..n+m-2.
// a must be convex: a[i+1] - a[i] never decreases. b is arbitrary. Both non-empty.
// |values| up to about 1e17.
vector<long long> minPlusConvex(const vector<long long>& a, const vector<long long>& b) {
    int n = a.size(), m = b.size();
    const long long BIG = 1e18;
    auto at = [&](int k, int j) -> long long {     // row k, column j means i = k - j
        if (j > k) return BIG + j;                 // i < 0, right of the real entries
        if (k - j >= n) return BIG - j;            // i too large, left of them
        return a[k - j] + b[j];
    };
    vector<int> best = rowMinima(n + m - 1, m, at);
    vector<long long> c(n + m - 1);
    for (int k = 0; k < n + m - 1; k++) c[k] = at(k, best[k]);
    return c;
}
