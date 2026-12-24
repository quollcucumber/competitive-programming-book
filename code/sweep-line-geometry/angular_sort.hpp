#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// 0 for angles in [0, 180) degrees, 1 for angles in [180, 360).
int half(P v) { return v.y < 0 || (v.y == 0 && v.x < 0); }

// Counterclockwise order starting from the positive x-axis. Not for the zero vector.
bool angleLess(P a, P b) {
    if (half(a) != half(b)) return half(a) < half(b);
    return a.cross(b) > 0;
}
