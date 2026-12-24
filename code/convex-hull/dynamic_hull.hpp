#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

struct UpperHull {
    map<ll, ll> h;  // x -> y of the corners, from left to right

    // Is q on or below the upper hull (and between its left and right ends)?
    bool covers(P q) const {
        auto r = h.lower_bound(q.x);
        if (r == h.end()) return false;
        if (r->first == q.x) return q.y <= r->second;
        if (r == h.begin()) return false;
        auto l = prev(r);
        return cross({l->first, l->second}, {r->first, r->second}, q) <= 0;
    }

    void add(P q) {
        if (covers(q)) return;
        h[q.x] = q.y;
        auto it = h.find(q.x);
        // Is the corner m useless between its neighbours l and r?
        auto useless = [&](auto l, auto m, auto r) {
            return cross({l->first, l->second}, {m->first, m->second},
                         {r->first, r->second}) >= 0;
        };
        while (it != h.begin() && prev(it) != h.begin() &&
               useless(prev(it, 2), prev(it), it)) h.erase(prev(it));
        while (next(it) != h.end() && next(it, 2) != h.end() &&
               useless(it, next(it), next(it, 2))) h.erase(next(it));
    }
};

struct DynamicHull {  // insertions only, |coordinate| <= 1e9
    UpperHull up, down;  // down stores the points mirrored in the x-axis
    void add(P q) { up.add(q), down.add({q.x, -q.y}); }
    bool contains(P q) const { return up.covers(q) && down.covers({q.x, -q.y}); }
};
