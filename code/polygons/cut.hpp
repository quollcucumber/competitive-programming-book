#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// The part of a convex polygon p on the left of the directed line a -> b
// (points on the line are kept). Empty if nothing is left.
vector<D> cutLeft(const vector<D>& p, D a, D b) {
    const double EPS = 1e-9;
    vector<D> res;
    for (int i = 0, n = p.size(); i < n; i++) {
        D c = p[i], d = p[(i + 1) % n];
        double sc = (b - a).cross(c - a), sd = (b - a).cross(d - a);
        if (sc >= -EPS) res.push_back(c);
        if ((sc > EPS && sd < -EPS) || (sc < -EPS && sd > EPS))
            res.push_back(c + (d - c) * (sc / (sc - sd)));  // where cd meets the line
    }
    return res;
}
