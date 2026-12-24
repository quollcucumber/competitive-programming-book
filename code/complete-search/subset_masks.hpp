#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of subsets of a with sum exactly target. O(2^n * n), for n = a.size() <= 30.
long long countSubsetsByMask(const vector<long long>& a, long long target) {
    int n = a.size();
    long long count = 0;
    for (int mask = 0; mask < 1 << n; mask++) {
        long long sum = 0;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) sum += a[i];
        if (sum == target) count++;
    }
    return count;
}
