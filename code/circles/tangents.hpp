#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "circles/point.hpp"

// Common tangent lines of A and B (centres must differ), one pair per line:
// first = touching point on A, second = touching point on B.
// The outer tangents come first. A radius may be 0, which means a single point.
// If the circles touch each other, one line has both touching points equal.
vector<pair<P, P>> commonTangents(Circle A, Circle B) {
    vector<pair<P, P>> res;
    P d = B.c - A.c;
    ld D = len2(d);
    for (int s : {1, -1}) {                   // 1: outer tangents, -1: inner tangents
        ld q = s * B.r - A.r;                 // the unit normal n needs dot(n, d) == q
        ld h2 = D - q * q;
        if (h2 < -EPS * max((ld)1, D)) continue;
        ld h = sqrtl(max((ld)0, h2));
        if (h2 <= EPS * max((ld)1, D)) h = 0;
        for (int side : {1, -1}) {
            P n = (d * q + turnLeft(d) * (side * h)) / D;
            res.push_back({A.c - n * A.r, B.c - n * (s * B.r)});
            if (h == 0) break;                // both choices give the same line
        }
        if (B.r == 0) break;                  // inner and outer tangents are the same
    }
    return res;
}
