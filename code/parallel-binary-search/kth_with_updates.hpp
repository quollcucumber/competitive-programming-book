#pragma once
#include <bits/stdc++.h>
using namespace std;

// Offline k-th smallest in a range, with point assignments. Positions are 0-based.
struct RangeKth {
    // kind 0: one copy of value x at position l appears (r = +1) or disappears (r = -1)
    // kind 1: question number id, the k-th smallest (k is stored in x) in l..r inclusive
    struct Event { int kind, l, r, x, id; };
    vector<int> a;
    vector<Event> ev;
    int questions = 0;

    RangeKth(const vector<int>& start) : a(start) {
        for (int i = 0; i < (int)a.size(); i++) ev.push_back({0, i, 1, a[i], -1});
    }
    void assign(int i, int x) {
        ev.push_back({0, i, -1, a[i], -1});
        ev.push_back({0, i, 1, a[i] = x, -1});
    }
    void ask(int l, int r, int k) {  // 1 <= k <= r - l + 1
        ev.push_back({1, l, r, k, questions++});
    }

    vector<int> run() {
        vector<int> vals, ans(questions), tree(a.size() + 1, 0);
        for (auto& e : ev) if (e.kind == 0) vals.push_back(e.x);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        auto add = [&](int i, int d) {
            for (i++; i < (int)tree.size(); i += i & -i) tree[i] += d;
        };
        auto sum = [&](int i) {
            int s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        };

        // Every question in list has its answer among vals[lo..hi]; list is in time order
        // and holds exactly the kind 0 events with values in that interval.
        auto solve = [&](auto&& self, vector<Event> list, int lo, int hi) -> void {
            if (list.empty()) return;
            if (lo == hi) {
                for (auto& e : list) if (e.kind == 1) ans[e.id] = vals[lo];
                return;
            }
            int mid = (lo + hi) / 2;
            vector<Event> small, large;
            for (auto& e : list) {
                if (e.kind == 0) {
                    if (e.x <= vals[mid]) add(e.l, e.r), small.push_back(e);
                    else large.push_back(e);
                } else {
                    int have = sum(e.r + 1) - sum(e.l);  // values <= vals[mid] in the range
                    if (e.x <= have) small.push_back(e);
                    else e.x -= have, large.push_back(e);
                }
            }
            for (auto& e : small) if (e.kind == 0) add(e.l, -e.r);  // undo
            vector<Event>().swap(list);
            self(self, move(small), lo, mid);
            self(self, move(large), mid + 1, hi);
        };
        if (!vals.empty()) solve(solve, ev, 0, (int)vals.size() - 1);
        return ans;
    }
};
