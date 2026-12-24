#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of different non-empty substrings, from the LCP array of a string.
long long countDistinctSubstrings(const vector<int>& lcp) {
    long long n = lcp.size(), total = n * (n + 1) / 2;
    for (int h : lcp) total -= h;
    return total;
}
