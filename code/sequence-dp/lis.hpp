#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions of a longest strictly increasing subsequence, in increasing order.
// For "not decreasing", replace lower_bound by upper_bound.
vector<int> longestIncreasing(const vector<int>& a) {
    int n = a.size();
    vector<int> tail;            // tail[k] = smallest last value of length k+1
    vector<int> tailPos;         // position in a where that value stands
    vector<int> prev(n, -1);     // position of the element before a[i]
    for (int i = 0; i < n; i++) {
        int k = lower_bound(tail.begin(), tail.end(), a[i]) - tail.begin();
        if (k == (int)tail.size()) { tail.push_back(0); tailPos.push_back(0); }
        tail[k] = a[i];
        tailPos[k] = i;
        if (k > 0) prev[i] = tailPos[k - 1];
    }
    vector<int> pos;
    for (int i = tailPos.empty() ? -1 : tailPos.back(); i != -1; i = prev[i])
        pos.push_back(i);
    reverse(pos.begin(), pos.end());
    return pos;
}
