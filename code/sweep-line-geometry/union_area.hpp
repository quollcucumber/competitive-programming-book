#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Rect { ll x1, y1, x2, y2; };  // x1 < x2, y1 < y2

struct CoverTree {
    vector<ll> ys;           // sorted different y values; leaf i is [ys[i], ys[i+1]]
    vector<int> full;        // rectangles stored exactly at this node
    vector<ll> covered;      // covered length, looking only at this node and below
    CoverTree(vector<ll> y) : ys(y), full(4 * y.size()), covered(4 * y.size()) {}

    // Add v (+1 or -1) on [a, b), where a and b are values from ys.
    void add(int node, int l, int r, ll a, ll b, int v) {  // node covers leaves [l, r)
        if (b <= ys[l] || ys[r] <= a) return;
        if (a <= ys[l] && ys[r] <= b) full[node] += v;
        else {
            int m = (l + r) / 2;
            add(2 * node, l, m, a, b, v);
            add(2 * node + 1, m, r, a, b, v);
        }
        if (full[node] > 0) covered[node] = ys[r] - ys[l];
        else covered[node] = r - l == 1 ? 0 : covered[2 * node] + covered[2 * node + 1];
    }
};

ll unionArea(const vector<Rect>& rects) {
    if (rects.empty()) return 0;
    vector<ll> ys;
    vector<array<ll, 4>> events;  // (x, y1, y2, +1 or -1)
    for (auto& r : rects) {
        ys.push_back(r.y1), ys.push_back(r.y2);
        events.push_back({r.x1, r.y1, r.y2, 1});
        events.push_back({r.x2, r.y1, r.y2, -1});
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(events.begin(), events.end(), [](auto& p, auto& q) { return p[0] < q[0]; });
    CoverTree tree(ys);
    ll area = 0, lastX = events[0][0];
    for (auto [x, y1, y2, v] : events) {
        area += tree.covered[1] * (x - lastX);
        lastX = x;
        tree.add(1, 0, ys.size() - 1, y1, y2, v);
    }
    return area;
}
