#pragma once
#include <bits/stdc++.h>
using namespace std;

// Half-open range [lo, hi) of indices k with p a prefix of suffix sa[k].
// p occurs hi - lo times. O(|p| log n).
pair<int, int> findPattern(const string& s, const vector<int>& sa, const string& p) {
    // compare looks at no more than |p| letters of the suffix
    auto below = [&](int i, const string& q) { return s.compare(i, q.size(), q) < 0; };
    auto above = [&](const string& q, int i) { return s.compare(i, q.size(), q) > 0; };
    int lo = lower_bound(sa.begin(), sa.end(), p, below) - sa.begin();
    int hi = upper_bound(sa.begin(), sa.end(), p, above) - sa.begin();
    return {lo, hi};
}
