#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest sum of exactly k elements of a, no two of them next to each other.
// Needs 0 <= k <= (n + 1) / 2 and sums of |a[i]| below 1e17.
long long bestNonAdjacent(const vector<long long>& a, int k) {
    const long long NONE = -1e18;  // value of the walls at both ends
    int n = a.size();
    vector<long long> val(n + 2, NONE);
    vector<int> L(n + 2), R(n + 2);
    vector<bool> gone(n + 2, false);
    priority_queue<pair<long long, int>> pq;
    for (int i = 0; i <= n + 1; i++) L[i] = i - 1, R[i] = i + 1;
    for (int i = 1; i <= n; i++) pq.push({val[i] = a[i - 1], i});
    long long total = 0;
    while (k > 0) {
        auto [v, i] = pq.top();
        pq.pop();
        if (gone[i] || v != val[i]) continue;  // an out-of-date entry
        total += v;
        k--;
        int l = L[i], r = R[i];
        if (l == 0 || r == n + 1) val[i] = NONE;  // no neighbour on one side: no undo
        else val[i] = val[l] + val[r] - v;        // choosing i again swaps i for l and r
        if (l != 0) gone[l] = true, L[i] = L[l], R[L[i]] = i;
        if (r != n + 1) gone[r] = true, R[i] = R[r], L[R[i]] = i;
        pq.push({val[i], i});
    }
    return total;
}
