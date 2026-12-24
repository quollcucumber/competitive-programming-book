#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/segments.hpp"

// 1: q is strictly inside, 0: on the boundary, -1: outside.
// p is any simple polygon, in either direction.
int whereInPolygon(const vector<P>& p, P q) {
    bool inside = false;
    for (int i = 0, n = p.size(); i < n; i++) {
        P a = p[i], b = p[(i + 1) % n];
        if (onSegment(q, a, b)) return 0;
        if (a.y > b.y) swap(a, b);  // now a is the lower end
        // Does the edge have one end at height <= q.y and one above q.y,
        // and does it pass to the right of q?
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0) inside = !inside;
    }
    return inside ? 1 : -1;
}
