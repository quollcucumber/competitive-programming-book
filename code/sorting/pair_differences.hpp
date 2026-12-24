#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sum of |a[i] - a[j]| over all pairs i < j. O(n log n).
long long sumOfPairDifferences(vector<long long> a) {
    sort(a.begin(), a.end());
    long long n = a.size(), sum = 0;
    for (long long i = 0; i < n; i++)
        sum += a[i] * (i - (n - 1 - i));       // i elements before it, n-1-i after it
    return sum;
}
