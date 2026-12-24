#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "circles/point.hpp"

// Area covered by at least one circle. O(n^2 log n).
ld unionArea(const vector<Circle>& a) {
    int n = a.size();
    ld twice = 0;
    for (int i = 0; i < n; i++) {
        P c = a[i].c;
        ld r = a[i].r;
        vector<pair<ld, ld>> hidden;          // angle intervals inside another circle
        bool swallowed = r <= 0;
        for (int j = 0; j < n && !swallowed; j++) {
            if (i == j) continue;
            P d = a[j].c - c;
            ld dist = len(d), R = a[j].r;
            if (dist + r <= R + EPS) {        // i is inside j; of two equal circles
                bool same = dist < EPS && fabsl(r - R) < EPS;      // the first survives
                if (!same || j < i) swallowed = true;
                continue;
            }
            if (dist >= r + R || dist + R <= r) continue;          // no arc is hidden
            ld mid = atan2l(d.y, d.x);
            ld cosine = (r * r + dist * dist - R * R) / (2 * r * dist);
            ld half = acosl(clamp(cosine, (ld)-1, (ld)1));
            ld lo = mid - half, hi = mid + half;
            if (lo < -PI) hidden.push_back({lo + 2 * PI, PI}), lo = -PI;
            if (hi > PI) hidden.push_back({-PI, hi - 2 * PI}), hi = PI;
            hidden.push_back({lo, hi});
        }
        if (swallowed) continue;
        hidden.push_back({PI, PI});           // sentinel, closes the last gap
        sort(hidden.begin(), hidden.end());
        ld reach = -PI;                       // everything before this angle is handled
        for (auto [lo, hi] : hidden) {
            if (lo > reach)                   // the arc from reach to lo is exposed
                twice += r * r * (lo - reach) + r * c.x * (sinl(lo) - sinl(reach))
                         - r * c.y * (cosl(lo) - cosl(reach));
            reach = max(reach, hi);
        }
    }
    return twice / 2;
}
