#pragma once
#include <bits/stdc++.h>
using namespace std;

// The k-th smallest of all n * m sums a[i] + b[j], counting repeats; 1 <= k <= n * m.
// Both arrays must be sorted in increasing order and non-empty.
long long kthPairSum(const vector<int>& a, const vector<int>& b, long long k) {
    auto countAtMost = [&](long long x) {
        long long count = 0;
        int j = b.size();                      // b[0..j) are the partners that still fit
        for (int v : a) {
            while (j > 0 && (long long)v + b[j - 1] > x) j--;
            count += j;
        }
        return count;
    };
    long long lo = (long long)a[0] + b[0] - 1;          // no sum is this small
    long long hi = (long long)a.back() + b.back();      // every sum is at most this
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (countAtMost(mid) >= k) hi = mid;
        else lo = mid;
    }
    return hi;
}
