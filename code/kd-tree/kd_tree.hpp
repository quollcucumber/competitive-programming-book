#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Site { ll x, y; int id; };
struct Box { ll x1, y1, x2, y2; };              // closed: x1 <= x <= x2, y1 <= y <= y2
struct Nearest { ll d2 = LLONG_MAX; int id = -1; };       // squared distance and site

// Static 2-d tree, coordinates up to 1e9 in size. The subtree of a node is a range
// [l, r) of p. Its root is the middle position m, and box[m] encloses the whole range.
struct KdTree {
    vector<Site> p;
    vector<Box> box;

    KdTree(vector<Site> s = {}) : p(s), box(s.size()) { build(0, p.size(), 0); }
    void build(int l, int r, int axis) {        // axis 0 splits by x, axis 1 by y
        if (l >= r) return;
        int m = (l + r) / 2;
        nth_element(p.begin() + l, p.begin() + m, p.begin() + r, [&](auto& a, auto& b) {
            return axis == 0 ? a.x < b.x : a.y < b.y;
        });
        Box b{p[l].x, p[l].y, p[l].x, p[l].y};
        for (int i = l; i < r; i++)
            b = {min(b.x1, p[i].x), min(b.y1, p[i].y),
                 max(b.x2, p[i].x), max(b.y2, p[i].y)};
        box[m] = b;
        build(l, m, !axis), build(m + 1, r, !axis);
    }

    // Squared distance from (x, y) to the box of [l, r), 0 if inside it.
    ll boxDist(int l, int r, ll x, ll y) const {
        if (l >= r) return LLONG_MAX;
        const Box& b = box[(l + r) / 2];
        ll dx = max({b.x1 - x, 0LL, x - b.x2}), dy = max({b.y1 - y, 0LL, y - b.y2});
        return dx * dx + dy * dy;
    }
    // Improves best with the sites of [l, r). First call: nearest(0, p.size(), ...).
    void nearest(int l, int r, ll x, ll y, Nearest& best) const {
        if (boxDist(l, r, x, y) >= best.d2) return;
        int m = (l + r) / 2;
        ll dx = p[m].x - x, dy = p[m].y - y;
        if (dx * dx + dy * dy < best.d2) best = {dx * dx + dy * dy, p[m].id};
        bool leftFirst = boxDist(l, m, x, y) <= boxDist(m + 1, r, x, y);
        if (leftFirst) nearest(l, m, x, y, best);
        nearest(m + 1, r, x, y, best);
        if (!leftFirst) nearest(l, m, x, y, best);
    }
    // Number of sites of [l, r) in the closed rectangle q.
    int count(int l, int r, const Box& q) const {
        if (l >= r) return 0;
        int m = (l + r) / 2;
        const Box& b = box[m];
        if (b.x2 < q.x1 || q.x2 < b.x1 || b.y2 < q.y1 || q.y2 < b.y1) return 0;
        if (q.x1 <= b.x1 && b.x2 <= q.x2 && q.y1 <= b.y1 && b.y2 <= q.y2) return r - l;
        bool in = q.x1 <= p[m].x && p[m].x <= q.x2 && q.y1 <= p[m].y && p[m].y <= q.y2;
        return in + count(l, m, q) + count(m + 1, r, q);
    }
};
