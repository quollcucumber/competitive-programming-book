#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Is p on the closed segment ab? Also correct when a == b.
bool onSegment(P p, P a, P b) {
    return cross(a, b, p) == 0 && (a - p).dot(b - p) <= 0;
}

// Do the closed segments ab and cd share at least one point?
bool segmentsMeet(P a, P b, P c, P d) {
    int c1 = sgn(cross(a, b, c)), c2 = sgn(cross(a, b, d));
    int c3 = sgn(cross(c, d, a)), c4 = sgn(cross(c, d, b));
    if (c1 * c2 < 0 && c3 * c4 < 0) return true;  // they cross in their interiors
    return onSegment(c, a, b) || onSegment(d, a, b) ||
           onSegment(a, c, d) || onSegment(b, c, d);
}
