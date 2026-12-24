#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Twice the signed area: positive if the vertices go counterclockwise.
// Exact when every |coordinate| <= 1e9.
ll doubledArea(const vector<P>& p) {
    ll s = 0;
    for (int i = 1; i + 1 < (int)p.size(); i++) s += cross(p[0], p[i], p[i + 1]);
    return s;
}

// Number of integer points on the boundary.
ll boundaryPoints(const vector<P>& p) {
    ll total = 0;
    for (int i = 0, n = p.size(); i < n; i++) {
        P e = p[(i + 1) % n] - p[i];
        total += gcd(e.x, e.y);
    }
    return total;
}

// Number of integer points strictly inside a simple polygon (Pick's theorem).
ll interiorPoints(const vector<P>& p) {
    return (abs(doubledArea(p)) - boundaryPoints(p) + 2) / 2;
}
