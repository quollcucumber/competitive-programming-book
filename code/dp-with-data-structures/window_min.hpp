#pragma once
#include <bits/stdc++.h>
using namespace std;

// Start on stone 0, finish on stone n-1, and jump forward by 1..k stones each time.
// Landing on stone i costs cost[i] (any sign), stone 0 included. Needs n, k >= 1. O(n).
long long cheapestCrossing(const vector<long long>& cost, int k) {
    int n = cost.size();
    vector<long long> f(n);
    deque<int> q;                          // indices increase, their f values increase too
    f[0] = cost[0];
    for (int i = 1; i < n; i++) {
        while (!q.empty() && f[q.back()] >= f[i - 1]) q.pop_back();
        q.push_back(i - 1);
        if (q.front() < i - k) q.pop_front();           // left the window [i-k, i-1]
        f[i] = cost[i] + f[q.front()];
    }
    return f[n - 1];
}
