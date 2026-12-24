#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// The point where the line through a, b meets the line through c, d.
// The lines must not be parallel: (b - a).cross(d - c) != 0.
D lineIntersection(P a, P b, P c, P d) {
    P u = b - a, v = d - c;
    double t = (double)(c - a).cross(v) / (double)u.cross(v);
    return {a.x + u.x * t, a.y + u.y * t};
}

// The line through a != b as A*x + B*y = C, scaled so that equal lines
// always give equal triples.
array<ll, 3> lineKey(P a, P b) {
    ll A = b.y - a.y, B = a.x - b.x;
    ll g = gcd(A, B);  // std::gcd is never negative
    if (A < 0 || (A == 0 && B < 0)) g = -g;
    A /= g, B /= g;
    return {A, B, A * a.x + B * a.y};
}
