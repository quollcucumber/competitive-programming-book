#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// Positions 0..n-1 lie on a circle. Going round, the values rise to a best one and
// then fall. better(i, j) says whether i beats j strictly. Finds a best position.
template <class F>
int cyclicBest(int n, F better) {
    auto up = [&](int i) { return better((i + 1) % n, i); };
    if (n == 1 || (!up(0) && up(n - 1))) return 0;
    int lo = 0, hi = n - 1;  // the best position is in (lo, hi]
    bool upLo = up(0);
    while (hi - lo > 1) {
        int m = (lo + hi) / 2;
        bool upM = up(m);
        bool passed = upLo ? (!upM || better(lo, m)) : (!upM && better(m, lo));
        if (passed) hi = m;
        else lo = m, upLo = upM;
    }
    return hi;
}

// h: strictly convex, counterclockwise. A vertex with the largest dot product with dir.
int extremeVertex(const vector<P>& h, P dir) {
    return cyclicBest(h.size(), [&](int i, int j) { return (h[i] - h[j]).dot(dir) > 0; });
}

// q strictly outside h (at least 3 vertices). Seen from q, the vertex furthest
// clockwise: no vertex is to the right of the ray from q through it.
int rightTangent(const vector<P>& h, P q) {
    return cyclicBest(h.size(), [&](int i, int j) { return cross(q, h[i], h[j]) > 0; });
}

// The same with no vertex to the left of the ray.
int leftTangent(const vector<P>& h, P q) {
    return cyclicBest(h.size(), [&](int i, int j) { return cross(q, h[i], h[j]) < 0; });
}
