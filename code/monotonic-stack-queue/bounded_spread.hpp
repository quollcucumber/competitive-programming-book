#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "monotonic-stack-queue/mono_queue.hpp"

// Length of the longest subarray whose largest and smallest values differ by at most d.
// Needs d >= 0.
int longestBoundedSpread(const vector<long long>& a, long long d) {
    MinQueue lo, hi;  // hi stores negated values, so its minimum is -maximum
    int l = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        lo.push(r, a[r]);
        hi.push(r, -a[r]);
        while (-hi.min() - lo.min() > d) {
            l++;
            lo.dropBefore(l);
            hi.dropBefore(l);
        }
        best = max(best, r - l + 1);
    }
    return best;
}
