#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max_fenwick.hpp"

// Largest total weight of a strictly increasing subsequence of a (0 if empty). O(n log n).
long long bestIncreasingWeight(const vector<int>& a, const vector<long long>& w) {
    vector<int> xs = a;
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    MaxFenwick f(xs.size());                            // position = rank of the last value
    long long answer = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int r = lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin();
        long long here = w[i] + max(0LL, f.best(r));    // ranks below r: smaller values
        f.raise(r, here);
        answer = max(answer, here);
    }
    return answer;
}
