#pragma once
#include <bits/stdc++.h>
using namespace std;

// Can a be cut into at most k consecutive groups, each with sum <= cap?
bool canSplit(const vector<int>& a, int k, long long cap) {
    int groups = 1;
    long long sum = 0;                         // sum of the group being filled
    for (int x : a) {
        if (x > cap) return false;
        if (sum + x > cap) {                   // x does not fit, so open a new group
            groups++;
            sum = 0;
        }
        sum += x;
    }
    return groups <= k;
}

// Smallest possible value of the largest group sum. Needs n >= 1, k >= 1, a[i] >= 0.
long long smallestLargestSum(const vector<int>& a, int k) {
    long long lo = *max_element(a.begin(), a.end()) - 1LL;   // too small for one element
    long long hi = accumulate(a.begin(), a.end(), 0LL);      // one group is enough
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (canSplit(a, k, mid)) hi = mid;
        else lo = mid;
    }
    return hi;
}
