#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// h: strictly convex, counterclockwise, n >= 1.
// Smallest area of a rectangle, tilted in any way, that contains h.
double minRectangleArea(const vector<P>& h) {
    int n = h.size();
    if (n <= 2) return 0;
    double best = 1e300;
    int right = 1, top = 1, left = 1;
    for (int i = 0; i < n; i++) {
        P a = h[i], e = h[(i + 1) % n] - a;  // think of e as pointing right
        auto step = [&](int j) { return h[(j + 1) % n] - h[j]; };
        while (e.dot(step(right)) > 0) right = (right + 1) % n;
        while (e.cross(step(top)) > 0) top = (top + 1) % n;
        if (i == 0) left = top;  // the leftmost vertex comes after the top one
        while (e.dot(step(left)) < 0) left = (left + 1) % n;
        double height = e.cross(h[top] - a);         // times |e|
        double base = e.dot(h[right] - h[left]);     // times |e|
        best = min(best, height * base / e.norm2());
    }
    return best;
}
