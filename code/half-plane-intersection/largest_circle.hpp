#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "half-plane-intersection/lp.hpp"

// Largest r such that some circle of radius r satisfies all the constraints, or -1
// if not even a point does. Coordinates of the region are at most M in size.
ld largestCircle(const vector<Row>& rows, ld M) {
    auto fits = [&](ld r) {
        auto moved = rows;
        for (Row& w : moved) w.c -= r * hypotl(w.a, w.b);
        return solveLP(moved, 0, 1, M).has_value();
    };
    if (!fits(0)) return -1;
    ld lo = 0, hi = M;
    for (int it = 0; it < 60; it++) {
        ld mid = (lo + hi) / 2;
        (fits(mid) ? lo : hi) = mid;
    }
    return lo;
}
