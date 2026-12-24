#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/distance.hpp"
#include "rotating-calipers/minkowski.hpp"

// Distance between two convex polygons with at least 3 vertices each,
// 0 if they touch or overlap. Both strictly convex and counterclockwise.
double polygonDistance(const vector<P>& a, vector<P> b) {
    for (P& q : b) q = q * -1;  // a half turn, so still counterclockwise
    vector<P> s = minkowskiSum(a, b);
    P o{0, 0};
    double best = 1e18;
    bool inside = true;
    for (int i = 0, k = s.size(); i < k; i++) {
        P u = s[i], v = s[(i + 1) % k];
        if (cross(u, v, o) < 0) inside = false;
        best = min(best, distToSegment(o, u, v));
    }
    return inside ? 0 : best;
}
