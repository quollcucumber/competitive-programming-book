#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// h: strictly convex, counterclockwise, n >= 1.
// Width of the narrowest strip between two parallel lines that contains h.
double minWidth(const vector<P>& h) {
    int n = h.size();
    if (n <= 2) return 0;
    double best = 1e18;
    for (int i = 0, j = 1; i < n; i++) {
        P a = h[i], b = h[(i + 1) % n];
        while ((b - a).cross(h[(j + 1) % n] - h[j]) > 0) j = (j + 1) % n;
        best = min(best, cross(a, b, h[j]) / length(b - a));
    }
    return best;
}
