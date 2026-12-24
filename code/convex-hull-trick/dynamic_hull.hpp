#pragma once
#include <bits/stdc++.h>
using namespace std;

// Minimum over lines y = m*x + b. Lines and integer queries come in any order.
struct DynamicHull {
    struct Line {
        long long m, b;
        mutable long long last;   // largest integer x where this line is the answer
    };
    struct Order {                // steepest first, which is also increasing `last`
        using is_transparent = void;
        bool operator()(const Line& p, const Line& q) const { return p.m > q.m; }
        bool operator()(const Line& p, long long x) const { return p.last < x; }
    };
    static constexpr long long INF = LLONG_MAX;
    set<Line, Order> hull;

    static long long floorDiv(long long a, long long b) {    // b > 0
        return a / b - (a % b < 0);
    }
    // l.m > r.m. Largest integer x at which l is not above r.
    static long long lastWin(const Line& l, const Line& r) {
        return floorDiv(r.b - l.b, l.m - r.m);
    }
    void add(long long m, long long b) {
        auto same = hull.find(Line{m, b, 0});
        if (same != hull.end()) {
            if (same->b <= b) return;
            hull.erase(same);
        }
        auto it = hull.insert(Line{m, b, INF}).first;
        auto right = next(it);
        if (it != hull.begin() && right != hull.end()
            && lastWin(*it, *right) <= lastWin(*prev(it), *it)) {
            hull.erase(it);                                  // new line is hidden
            return;
        }
        while (right != hull.end() && lastWin(*it, *right) >= right->last
               && right->last != INF)
            right = hull.erase(right);                       // right one got covered
        if (right != hull.end()) it->last = lastWin(*it, *right);
        while (it != hull.begin()) {
            auto left = prev(it);
            left->last = lastWin(*left, *it);
            if (left == hull.begin() || prev(left)->last < left->last) break;
            hull.erase(left);                                // left one got covered
        }
    }
    long long query(long long x) const {                     // needs at least one line
        auto it = hull.lower_bound(x);                       // first with last >= x
        return it->m * x + it->b;
    }
};
