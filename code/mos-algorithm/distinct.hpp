#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mos-algorithm/mo.hpp"

// Number of different values in each query range. Needs 0 <= a[i] < n.
vector<int> distinctInRanges(const vector<int>& a, const vector<MoQuery>& qs) {
    vector<int> cnt(a.size(), 0), ans(qs.size());
    int distinct = 0;
    runMo(a.size(), qs,
          [&](int i) { if (cnt[a[i]]++ == 0) distinct++; },
          [&](int i) { if (--cnt[a[i]] == 0) distinct--; },
          [&](int id) { ans[id] = distinct; });
    return ans;
}
