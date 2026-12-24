#pragma once
#include <bits/stdc++.h>
using namespace std;

// All 2^m subset sums of v (m = size of v) in increasing order, repeats included.
vector<long long> sortedSubsetSums(const vector<long long>& v) {
    vector<long long> sums = {0};
    for (long long x : v) {
        vector<long long> with = sums, both(2 * sums.size());
        for (auto& s : with) s += x;  // still sorted
        merge(sums.begin(), sums.end(), with.begin(), with.end(), both.begin());
        sums.swap(both);
    }
    return sums;
}

// Largest subset sum of a that is at most S. Needs S >= 0, so that the empty set is
// allowed. Practical for up to about 44 numbers.
long long bestSubsetSum(const vector<long long>& a, long long S) {
    size_t h = a.size() / 2;
    auto L = sortedSubsetSums(vector<long long>(a.begin(), a.begin() + h));
    auto R = sortedSubsetSums(vector<long long>(a.begin() + h, a.end()));
    long long best = LLONG_MIN;
    int j = (int)R.size() - 1;
    for (long long x : L) {
        while (j >= 0 && x + R[j] > S) j--;  // larger x allows only smaller partners
        if (j < 0) break;
        best = max(best, x + R[j]);
    }
    return best;
}
