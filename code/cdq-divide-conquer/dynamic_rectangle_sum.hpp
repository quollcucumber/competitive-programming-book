#pragma once
#include <bits/stdc++.h>
using namespace std;

// A list of operations in time order on points in the plane. x and y can be any ints.
struct RectangleSums {
    // query == -1: add weight w at (x, y). Otherwise a prefix question, w = +1 or -1.
    struct Event { int x, y; long long w; int query; };
    vector<Event> ev;
    int queries = 0;

    void addPoint(int x, int y, long long w) { ev.push_back({x, y, w, -1}); }
    int askRectangle(int x1, int y1, int x2, int y2) {  // [x1, x2) x [y1, y2)
        // A prefix event (x, y) asks for the points with x' < x and y' < y.
        ev.push_back({x2, y2, 1, queries});
        ev.push_back({x1, y2, -1, queries});
        ev.push_back({x2, y1, -1, queries});
        ev.push_back({x1, y1, 1, queries});
        return queries++;
    }

    vector<long long> run() {  // answers in the order of asking; call it once
        vector<int> ys;
        for (auto& e : ev) ys.push_back(e.y);
        sort(ys.begin(), ys.end());
        for (auto& e : ev) e.y = lower_bound(ys.begin(), ys.end(), e.y) - ys.begin() + 1;
        vector<long long> tree(ys.size() + 1, 0), ans(queries, 0);
        auto add = [&](int i, long long v) {
            for (; i < (int)tree.size(); i += i & -i) tree[i] += v;
        };
        auto sum = [&](int i) {
            long long s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        };
        // Leaves ev[l..r) sorted by x.
        auto solve = [&](auto&& self, int l, int r) -> void {
            if (r - l < 2) return;
            int m = (l + r) / 2, i = l;
            self(self, l, m);
            self(self, m, r);
            for (int j = m; j < r; j++) {
                if (ev[j].query == -1) continue;
                for (; i < m && ev[i].x < ev[j].x; i++)
                    if (ev[i].query == -1) add(ev[i].y, ev[i].w);
                ans[ev[j].query] += ev[j].w * sum(ev[j].y - 1);
            }
            while (i > l) {
                i--;
                if (ev[i].query == -1) add(ev[i].y, -ev[i].w);
            }
            inplace_merge(ev.begin() + l, ev.begin() + m, ev.begin() + r,
                          [](const Event& p, const Event& q) { return p.x < q.x; });
        };
        solve(solve, 0, ev.size());
        return ans;
    }
};
