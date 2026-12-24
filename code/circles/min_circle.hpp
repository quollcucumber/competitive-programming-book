#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "circles/point.hpp"

Circle onDiameter(P a, P b) { return {(a + b) / 2, len(a - b) / 2}; }

// Circle through three points that are not on one line.
Circle circumcircle(P a, P b, P c) {
    P u = b - a, v = c - a;
    P w = turnLeft(v * len2(u) - u * len2(v)) / (2 * cross(u, v));
    P centre = a - w;
    return {centre, len(w)};
}

bool outside(P p, const Circle& o) {
    return len(p - o.c) > o.r + 1e-10L * max((ld)1, o.r);
}

// Smallest circle containing all points. Expected O(n). Needs at least one point.
Circle smallestEnclosingCircle(vector<P> p, unsigned seed = 712367) {
    shuffle(p.begin(), p.end(), mt19937(seed));
    Circle o{p[0], 0};
    int n = p.size();
    for (int i = 1; i < n; i++) {
        if (!outside(p[i], o)) continue;
        o = {p[i], 0};                             // p[i] is on the boundary from here
        for (int j = 0; j < i; j++) {
            if (!outside(p[j], o)) continue;
            o = onDiameter(p[i], p[j]);            // p[i] and p[j] are on the boundary
            for (int k = 0; k < j; k++)
                if (outside(p[k], o)) o = circumcircle(p[i], p[j], p[k]);
        }
    }
    return o;
}
