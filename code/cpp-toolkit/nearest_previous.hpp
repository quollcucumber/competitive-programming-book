#pragma once
#include <bits/stdc++.h>
using namespace std;

// For each i: the smallest distance |a[i] - a[j]| over all j < i, or -1 for i = 0.
vector<long long> nearestPrevious(const vector<long long>& a) {
    vector<long long> answer;
    set<long long> seen;
    for (long long x : a) {
        long long best = -1;
        auto it = seen.lower_bound(x);  // first element >= x
        if (it != seen.end()) best = *it - x;
        if (it != seen.begin()) {
            long long below = *prev(it);  // last element < x
            if (best == -1 || x - below < best) best = x - below;
        }
        answer.push_back(best);
        seen.insert(x);
    }
    return answer;
}
