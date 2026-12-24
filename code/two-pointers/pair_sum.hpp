#pragma once
#include <bits/stdc++.h>
using namespace std;

// a must be sorted in increasing order.
// Returns positions l < r with a[l] + a[r] == target, or {-1, -1}.
pair<int, int> pairWithSum(const vector<long long>& a, long long target) {
    int l = 0, r = (int)a.size() - 1;
    while (l < r) {
        long long sum = a[l] + a[r];
        if (sum == target) return {l, r};
        if (sum < target) l++;  // a[l] is too small for every partner left
        else r--;               // a[r] is too big for every partner left
    }
    return {-1, -1};
}
