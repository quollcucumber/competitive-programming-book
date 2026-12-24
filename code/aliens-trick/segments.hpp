#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "aliens-trick/penalty.hpp"

// Largest total of exactly k disjoint non-empty segments of a, 0 <= k <= a.size().
// Two chosen segments may touch.
long long bestSegments(const vector<long long>& a, long long k) {
    using State = pair<long long, long long>;            // {cost, number of segments}
    long long big = 1;
    for (long long x : a) big = max(big, llabs(x));
    auto solve = [&](long long L) {
        State closed{0, 0}, open{LLONG_MAX / 2, 0};      // open: last element is taken
        for (long long x : a) {
            State fresh = min(closed, open);             // a new segment starts here
            fresh.first += L, fresh.second++;
            open = min(open, fresh);
            open.first -= x;                             // costs are negated values
            closed = min(closed, open);
        }
        return closed;
    };
    return -exactly(k, -big, big * (long long)a.size() + 1, solve).first;
}
