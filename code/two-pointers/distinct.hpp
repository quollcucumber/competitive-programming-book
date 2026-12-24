#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of subarrays with at most k different values. Needs 0 <= a[i] < n.
long long countAtMostDistinct(const vector<int>& a, int k) {
    int n = a.size(), l = 0, distinct = 0;
    vector<int> cnt(n, 0);
    long long total = 0;
    for (int r = 0; r < n; r++) {
        if (cnt[a[r]]++ == 0) distinct++;
        while (distinct > k) {
            if (--cnt[a[l]] == 0) distinct--;
            l++;
        }
        total += r - l + 1;  // starts l, l+1, ..., r all work
    }
    return total;
}

long long countExactlyDistinct(const vector<int>& a, int k) {
    if (k == 0) return 0;
    return countAtMostDistinct(a, k) - countAtMostDistinct(a, k - 1);
}
