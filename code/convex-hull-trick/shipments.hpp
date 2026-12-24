#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "convex-hull-trick/monotone_hull.hpp"

// w[0..n-1] >= 0: units made on day 1..n. Each shipment costs C, each unit
// costs 1 per night in the store. Everything must be shipped by the end of day n.
long long cheapestShipping(const vector<long long>& w, long long C) {
    HullDeque lines;
    lines.add(0, 0);                          // j = 0: slope -P_0, intercept dp_0 + Q_0
    long long P = 0, Q = 0, dp = 0;
    for (long long i = 1; i <= (long long)w.size(); i++) {
        P += w[i - 1];                        // P_i = w_1 + ... + w_i
        Q += i * w[i - 1];                    // Q_i = 1*w_1 + ... + i*w_i
        dp = i * P - Q + C + lines.query(i);
        lines.add(-P, dp + Q);                // j = i becomes available
    }
    return dp;
}
