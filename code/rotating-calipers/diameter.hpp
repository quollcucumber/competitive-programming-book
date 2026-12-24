#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// h: strictly convex, counterclockwise, n >= 1.
// Largest squared distance between two of its points.
ll squaredDiameter(const vector<P>& h) {
    int n = h.size();
    if (n == 1) return 0;
    ll best = 0;
    for (int i = 0, j = 1; i < n; i++) {
        P a = h[i], b = h[(i + 1) % n];
        // Move j on while the next vertex is further from the line ab.
        while ((b - a).cross(h[(j + 1) % n] - h[j]) > 0) j = (j + 1) % n;
        best = max({best, (h[j] - a).norm2(), (h[j] - b).norm2()});
    }
    return best;
}
