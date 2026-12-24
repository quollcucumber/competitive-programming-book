#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// 1: q is strictly inside, 0: on the boundary, -1: outside.
// p: strictly convex (no three vertices on a line), counterclockwise, n >= 3.
int whereInConvex(const vector<P>& p, P q) {
    int n = p.size();
    ll first = cross(p[0], p[1], q), last = cross(p[0], p[n - 1], q);
    if (first < 0 || last > 0) return -1;  // outside the wedge at p[0]
    int lo = 1, hi = n - 1;
    while (hi - lo > 1) {  // q is not right of p[0]p[lo], not left of p[0]p[hi]
        int mid = (lo + hi) / 2;
        if (cross(p[0], p[mid], q) >= 0) lo = mid;
        else hi = mid;
    }
    ll side = cross(p[lo], p[hi], q);
    if (side < 0) return -1;
    return side == 0 || first == 0 || last == 0 ? 0 : 1;
}
