#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "circles/point.hpp"

// Points where the infinite line through a and b (a != b) meets the circle: 0, 1 or 2.
// With 2 points, the first is the one met first when walking from a towards b.
vector<P> lineCircle(P a, P b, Circle o) {
    P u = (b - a) / len(b - a);              // unit direction
    P f = a + u * dot(o.c - a, u);           // foot of the perpendicular from the centre
    ld h2 = o.r * o.r - len2(f - o.c);       // squared half chord
    ld tol = EPS * max((ld)1, o.r);
    if (h2 < -tol) return {};
    if (h2 <= tol) return {f};
    ld h = sqrtl(h2);
    return {f - u * h, f + u * h};
}

// Common points of two circles with different centres: 0, 1 or 2.
// With 2 points, the first lies to the left of the ray from A.c to B.c.
vector<P> circleCircle(Circle A, Circle B) {
    P u = B.c - A.c;
    ld d = len(u);
    if (d < EPS) return {};                  // concentric: none, or infinitely many
    u = u / d;
    ld x = (A.r * A.r - B.r * B.r + d * d) / (2 * d);
    ld h2 = A.r * A.r - x * x, tol = EPS * max((ld)1, A.r);
    P m = A.c + u * x;
    if (h2 < -tol) return {};
    if (h2 <= tol) return {m};
    P up = turnLeft(u) * sqrtl(h2);
    return {m + up, m - up};
}
