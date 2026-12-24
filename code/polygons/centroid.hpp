#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Centre of mass of a simple polygon with non-zero area.
D centroid(const vector<P>& p) {
    double sx = 0, sy = 0, total = 0;
    for (int i = 1; i + 1 < (int)p.size(); i++) {
        P u = p[i] - p[0], v = p[i + 1] - p[0];
        double w = u.cross(v);  // twice the signed area of this triangle
        sx += w * (u.x + v.x);
        sy += w * (u.y + v.y);
        total += w;
    }
    return {p[0].x + sx / (3 * total), p[0].y + sy / (3 * total)};
}
