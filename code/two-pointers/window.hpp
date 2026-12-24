#pragma once
#include <bits/stdc++.h>
using namespace std;

// All a[i] >= 0. Length of the longest subarray with sum <= limit.
int longestWithSumAtMost(const vector<long long>& a, long long limit) {
    long long sum = 0;
    int l = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];                          // 1. let a[r] in
        while (l <= r && sum > limit) {       // 2. push elements out until valid
            sum -= a[l];
            l++;
        }
        best = max(best, r - l + 1);          // 3. [l, r] is the longest ending at r
    }
    return best;
}
