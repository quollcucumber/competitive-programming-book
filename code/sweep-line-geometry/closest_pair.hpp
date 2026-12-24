#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Smallest squared distance between two of at least 2 points, |coordinate| <= 1e9.
ll closestPair(vector<P> pts) {
    sort(pts.begin(), pts.end());
    set<pair<ll, ll>> strip;  // (y, x) of the points still close enough in x
    ll best = (pts[1] - pts[0]).norm2();
    size_t oldest = 0;
    for (P p : pts) {
        while (oldest < pts.size() && pts[oldest] < p &&
               (p.x - pts[oldest].x) * (p.x - pts[oldest].x) >= best) {
            strip.erase({pts[oldest].y, pts[oldest].x});
            oldest++;
        }
        ll d = (ll)sqrtl((long double)best) + 1;  // at least the real distance
        auto it = strip.lower_bound({p.y - d, LLONG_MIN});
        for (; it != strip.end() && it->first <= p.y + d; ++it)
            best = min(best, (p - P{it->second, it->first}).norm2());
        strip.insert({p.y, p.x});
    }
    return best;
}
