#pragma once
#include <bits/stdc++.h>
using namespace std;

// Length of the shortest nonempty subarray with sum >= need, or -1.
// Values may be negative; need >= 1.
int shortestWithSum(const vector<long long>& a, long long need) {
    int n = a.size(), best = n + 1;
    vector<long long> P(n + 1, 0);  // P[j] = a[0] + ... + a[j-1]
    for (int j = 0; j < n; j++) P[j + 1] = P[j] + a[j];
    deque<int> dq;                  // useful starts, P strictly increasing
    for (int j = 0; j <= n; j++) {
        while (!dq.empty() && P[j] - P[dq.front()] >= need) {
            best = min(best, j - dq.front());
            dq.pop_front();         // later ends would only be longer
        }
        while (!dq.empty() && P[dq.back()] >= P[j]) dq.pop_back();
        dq.push_back(j);
    }
    return best <= n ? best : -1;
}
