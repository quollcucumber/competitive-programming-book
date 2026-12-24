#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Convex hull, counterclockwise, starting at the smallest point (by x, then y).
// Duplicates are allowed. If keepCollinear, input points in the middle of a
// hull edge are listed too; otherwise only the corners are.
vector<P> convexHull(vector<P> pts, bool keepCollinear = false) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 2) return pts;
    if (keepCollinear) {  // a flat hull would list its middle points twice
        bool flat = true;
        for (P p : pts) flat = flat && cross(pts[0], pts.back(), p) == 0;
        if (flat) return pts;
    }
    vector<P> h;
    for (int phase = 0; phase < 2; phase++) {  // 0: lower chain, 1: upper chain
        size_t start = h.size();
        for (P p : pts) {
            while (h.size() >= start + 2) {
                ll turn = cross(h[h.size() - 2], h.back(), p);
                if (turn > 0 || (turn == 0 && keepCollinear)) break;
                h.pop_back();
            }
            h.push_back(p);
        }
        h.pop_back();  // this point starts the next chain
        reverse(pts.begin(), pts.end());
    }
    return h;
}
