#pragma once
#include <bits/stdc++.h>
using namespace std;

// p[i] = a[0] + ... + a[i-1], so p[0] = 0 and p has n + 1 entries.
vector<long long> prefixSums(const vector<long long>& a) {
    vector<long long> p(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); i++) p[i + 1] = p[i] + a[i];
    return p;
}

// Sum of a[l..r), that is a[l] + ... + a[r-1]. Needs 0 <= l <= r <= n.
long long rangeSum(const vector<long long>& p, int l, int r) {
    return p[r] - p[l];
}
