#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/segments.hpp"

// Distance from p to the line through a != b.
double distToLine(P p, P a, P b) {
    return abs((double)cross(a, b, p)) / length(b - a);
}

// Distance from p to the closed segment ab (a == b is allowed).
double distToSegment(P p, P a, P b) {
    if (a == b || (b - a).dot(p - a) <= 0) return length(p - a);  // a is nearest
    if ((a - b).dot(p - b) <= 0) return length(p - b);            // b is nearest
    return distToLine(p, a, b);
}

double segmentDistance(P a, P b, P c, P d) {
    if (segmentsMeet(a, b, c, d)) return 0;
    return min({distToSegment(a, c, d), distToSegment(b, c, d),
                distToSegment(c, a, b), distToSegment(d, a, b)});
}

// Foot of the perpendicular from p to the line through a != b.
D project(P p, P a, P b) {
    P u = b - a;
    double t = (double)(p - a).dot(u) / (double)u.norm2();
    return {a.x + u.x * t, a.y + u.y * t};
}
