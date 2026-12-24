#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "half-plane-intersection/half.hpp"

// Intersection of the half-planes and the box |x|, |y| <= M, in O(n log n).
// Returns the half-planes that carry an edge, anticlockwise, or {} if the area is 0.
// Needs (a, b) != (0, 0), |a|, |b| <= 2e9 and |c|, M <= 4e18.
vector<Half> intersect(vector<Half> h, ll M) {
    for (Half box : {Half{1, 0, M}, {0, 1, M}, {-1, 0, M}, {0, -1, M}}) h.push_back(box);
    sort(h.begin(), h.end(), [](const Half& f, const Half& g) {
        if (lowerHalf(f) != lowerHalf(g)) return lowerHalf(g);
        i128 t = turn(f, g);
        if (t != 0) return t > 0;
        auto size = [](const Half& x) { return (i128)llabs(x.a) + llabs(x.b); };
        return f.c * size(g) < g.c * size(f);          // the tighter one first
    });
    vector<Half> q(h.size());
    int l = 0, r = 0;                                  // the deque is q[l..r-1]
    for (size_t i = 0; i < h.size(); i++) {
        if (i && sameDirection(h[i - 1], h[i])) continue;
        while (r - l >= 2 && valueAt(q[r - 2], q[r - 1], h[i]) <= 0) r--;
        while (r - l >= 2 && valueAt(q[l], q[l + 1], h[i]) <= 0) l++;
        if (r > l && turn(q[r - 1], h[i]) <= 0) return {};
        q[r++] = h[i];
    }
    while (r - l > 2 && valueAt(q[r - 2], q[r - 1], q[l]) <= 0) r--;
    return vector<Half>(q.begin() + l, q.begin() + r);
}

// Corners of a result of intersect: corner i is on the borders of e[i] and e[i + 1].
vector<pair<long double, long double>> corners(const vector<Half>& e) {
    vector<pair<long double, long double>> p;
    for (size_t i = 0; i < e.size(); i++) {
        const Half &f = e[i], &g = e[(i + 1) % e.size()];
        long double d = turn(f, g);
        p.push_back({((i128)f.b * g.c - (i128)g.b * f.c) / d,
                     ((i128)g.a * f.c - (i128)f.a * g.c) / d});
    }
    return p;
}
