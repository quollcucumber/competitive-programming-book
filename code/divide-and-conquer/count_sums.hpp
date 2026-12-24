#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of pairs i < j in P[lo..hi) with P[j] - P[i] <= K. Sorts P[lo..hi).
long long countPairs(vector<long long>& P, int lo, int hi, long long K) {
    if (hi - lo <= 1) return 0;
    int mid = (lo + hi) / 2;
    long long total = countPairs(P, lo, mid, K) + countPairs(P, mid, hi, K);
    int j = mid;  // P[mid..j) are the right values that are small enough
    for (int i = lo; i < mid; i++) {
        while (j < hi && P[j] <= P[i] + K) j++;
        total += j - mid;
    }
    inplace_merge(P.begin() + lo, P.begin() + mid, P.begin() + hi);
    return total;
}

// Number of nonempty subarrays with sum at most K; values may be negative.
long long subarraysWithSumAtMost(const vector<long long>& a, long long K) {
    vector<long long> P(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); i++) P[i + 1] = P[i] + a[i];
    return countPairs(P, 0, P.size(), K);
}
