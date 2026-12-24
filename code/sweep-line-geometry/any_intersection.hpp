#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/segments.hpp"

struct Segment { P l, r; int id; };  // l < r, or l == r for a single point

// Is a below b at the sweep line? Used only while both touch the sweep line.
// If neither is below the other, they share a point.
struct Below {
    bool operator()(const Segment& a, const Segment& b) const {
        if (a.l.x == b.l.x && a.l.y != b.l.y) return a.l.y < b.l.y;
        if (a.l.x <= b.l.x) return cross(a.l, a.r, b.l) > 0;
        return cross(b.l, b.r, a.l) < 0;
    }
};

// Indices of two segments that share a point, or {-1, -1} if there are none.
pair<int, int> findIntersection(const vector<pair<P, P>>& segs) {
    int n = segs.size();
    vector<Segment> s(n);
    vector<tuple<ll, int, int>> events;  // (x, 0 = start or 1 = end, id)
    for (int i = 0; i < n; i++) {
        auto [a, b] = segs[i];
        if (b < a) swap(a, b);
        s[i] = {a, b, i};
        events.push_back({a.x, 0, i});
        events.push_back({b.x, 1, i});
    }
    sort(events.begin(), events.end());  // at equal x, starts come before ends
    set<Segment, Below> active;
    vector<set<Segment, Below>::iterator> where(n);
    auto meet = [&](const Segment& a, const Segment& b) {
        return segmentsMeet(a.l, a.r, b.l, b.r);
    };
    for (auto [x, type, i] : events) {
        if (type == 0) {
            auto [it, fresh] = active.insert(s[i]);
            if (!fresh) return {it->id, i};
            if (next(it) != active.end() && meet(s[i], *next(it))) return {i, next(it)->id};
            if (it != active.begin() && meet(s[i], *prev(it))) return {i, prev(it)->id};
            where[i] = it;
        } else {
            auto after = active.erase(where[i]);
            if (after != active.begin() && after != active.end() &&
                meet(*prev(after), *after)) return {prev(after)->id, after->id};
        }
    }
    return {-1, -1};
}
