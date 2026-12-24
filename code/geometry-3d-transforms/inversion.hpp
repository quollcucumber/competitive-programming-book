#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "circles/point.hpp"

// Inversion with centre o and power k = R * R.
P invert(P p, P o, ld k) { return o + (p - o) * (k / len2(p - o)); }       // p != o

// Image of a circle that does not pass through o: again a circle.
Circle invertCircle(Circle c, P o, ld k) {
    ld f = k / (len2(c.c - o) - c.r * c.r);
    return {o + (c.c - o) * f, c.r * fabsl(f)};
}
// Image of the line through a and b, which must not pass through o: a circle through o.
Circle invertLine(P a, P b, P o, ld k) {
    P foot = a + (b - a) * (dot(o - a, b - a) / len2(b - a));
    P far = invert(foot, o, k);
    return {(o + far) / 2, len(far - o) / 2};
}
