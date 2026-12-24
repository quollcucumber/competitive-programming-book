#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "prefix-function/prefix_function.hpp"

// All periods p of s with 1 <= p <= n, in increasing order. s is not empty.
vector<int> allPeriods(const string& s) {
    int n = s.size();
    vector<int> pi = prefixFunction(s), periods;
    for (int b = pi[n - 1]; b > 0; b = pi[b - 1]) periods.push_back(n - b);
    periods.push_back(n);              // the empty border
    return periods;
}

// Shortest u such that s is u repeated a whole number of times. Returns |u|.
int repeatingBlock(const string& s) {
    int n = s.size(), p = n - prefixFunction(s)[n - 1];
    return n % p == 0 ? p : n;
}

// cnt[k] = how many times the first k characters of s occur in s, for k >= 1.
vector<long long> prefixOccurrences(const string& s) {
    int n = s.size();
    vector<int> pi = prefixFunction(s);
    vector<long long> cnt(n + 1, 0);
    for (int k = 1; k <= n; k++) cnt[k] = 1;               // ends at its own last place
    for (int k = n; k >= 1; k--) cnt[pi[k - 1]] += cnt[k];
    return cnt;                                            // ignore cnt[0]
}
