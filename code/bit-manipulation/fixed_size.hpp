#pragma once
#include <bits/stdc++.h>
using namespace std;

// All masks of n bits with exactly k ones, in increasing order. Needs 1 <= k <= n <= 30.
vector<int> masksWithKOnes(int n, int k) {
    vector<int> masks;
    long long mask = (1LL << k) - 1;  // the k lowest bits
    while (mask < 1LL << n) {
        masks.push_back((int)mask);
        long long low = mask & -mask;     // lowest 1
        long long carried = mask + low;  // the lowest block of ones becomes one higher 1
        mask = carried | ((mask ^ carried) >> 2) / low;  // the other ones go to the bottom
    }
    return masks;
}
