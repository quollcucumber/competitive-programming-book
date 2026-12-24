#pragma once
#include <bits/stdc++.h>
using namespace std;

// The same with the piles in a circle: the last pile is also next to the first.
long long mergeCircle(const vector<long long>& a) {
    int n = a.size();
    vector<long long> pre(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; i++) pre[i + 1] = pre[i] + a[i % n];
    vector<vector<long long>> cost(2 * n + 1, vector<long long>(2 * n + 1, 0));
    for (int len = 2; len <= n; len++)           // never longer than one full turn
        for (int l = 0; l + len <= 2 * n; l++) {
            int r = l + len;
            long long best = LLONG_MAX;
            for (int m = l + 1; m < r; m++) best = min(best, cost[l][m] + cost[m][r]);
            cost[l][r] = best + pre[r] - pre[l];
        }
    long long answer = LLONG_MAX;
    for (int s = 0; s < n; s++) answer = min(answer, cost[s][s + n]);
    return answer;
}
