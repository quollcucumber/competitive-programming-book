#pragma once
#include <bits/stdc++.h>
using namespace std;

// Minimum over lines y = m*x + b.
// add: slopes m must be non-increasing.  query: x must be non-decreasing.
struct HullDeque {
    struct Line {
        long long m, b;
        long long at(long long x) const { return m * x + b; }
    };
    deque<Line> hull;

    // Slopes a.m > mid.m > c.m. Is mid never strictly below both others?
    static bool useless(const Line& a, const Line& mid, const Line& c) {
        return (__int128)(c.b - a.b) * (a.m - mid.m)
            <= (__int128)(mid.b - a.b) * (a.m - c.m);
    }
    void add(long long m, long long b) {
        if (!hull.empty() && hull.back().m == m) {
            if (hull.back().b <= b) return;   // parallel and not lower
            hull.pop_back();
        }
        Line c{m, b};
        while (hull.size() >= 2 && useless(hull[hull.size() - 2], hull.back(), c))
            hull.pop_back();
        hull.push_back(c);
    }
    long long query(long long x) {            // needs at least one line
        while (hull.size() >= 2 && hull[1].at(x) <= hull[0].at(x))
            hull.pop_front();                 // never best again for larger x
        return hull[0].at(x);
    }
};
