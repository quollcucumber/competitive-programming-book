#pragma once
#include <bits/stdc++.h>
using namespace std;

// ans[S][k] = sum of a[T] over all T that differ from S in exactly k bits.
// a has size 2^n. O(n^2 2^n) time, O(n 2^n) memory.
vector<vector<long long>> sumsByDistance(const vector<long long>& a, int n) {
    vector<vector<long long>> f(1 << n, vector<long long>(n + 1, 0));
    for (int S = 0; S < 1 << n; S++) f[S][0] = a[S];
    for (int i = 0; i < n; i++)
        for (int S = 0; S < 1 << n; S++) {
            if (S >> i & 1) continue;
            auto &x = f[S], &y = f[S | 1 << i];       // the two masks that swap information
            for (int k = i + 1; k >= 1; k--) {        // downwards, so k - 1 is still old
                x[k] += y[k - 1];
                y[k] += x[k - 1];
            }
        }
    return f;
}
