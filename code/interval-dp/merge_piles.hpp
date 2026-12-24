#pragma once
#include <bits/stdc++.h>
using namespace std;

// Cheapest way to merge neighbouring piles into one; a merge costs the new pile's size.
// Piles in a row. Sizes >= 0, at least one pile. Time O(n^3), memory O(n^2).
long long mergeRow(const vector<long long>& a) {
    int n = a.size();
    vector<long long> pre(n + 1, 0);  // pre[i] = a[0] + ... + a[i-1]
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    // cost[l][r] is for the piles l, l+1, ..., r-1 (half-open interval)
    vector<vector<long long>> cost(n + 1, vector<long long>(n + 1, 0));
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len <= n; l++) {
            int r = l + len;
            long long best = LLONG_MAX;
            for (int m = l + 1; m < r; m++) best = min(best, cost[l][m] + cost[m][r]);
            cost[l][r] = best + pre[r] - pre[l];
        }
    return cost[0][n];
}
