#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Add { int pos; long long amount; };        // amount >= 0
struct Goal { int l, r; long long need; };        // inclusive range l..r, 0-based

// All n counters start at 0 and adds[0], adds[1], ... happen in this order.
// ans[q] = the smallest t such that after the first t additions the sum over the range
// of goal q is at least its need, or adds.size() + 1 if that never happens.
vector<int> firstTimes(int n, const vector<Add>& adds, const vector<Goal>& goals) {
    int m = adds.size(), q = goals.size();
    vector<int> lo(q, 0), hi(q, m + 1);  // the answer lies in lo..hi, both inclusive
    while (true) {
        vector<vector<int>> at(m + 1);  // at[t]: goals that want to look at time t
        bool open = false;
        for (int i = 0; i < q; i++)
            if (lo[i] < hi[i]) at[(lo[i] + hi[i]) / 2].push_back(i), open = true;
        if (!open) return lo;
        vector<long long> tree(n + 1, 0);  // Fenwick tree, a new empty one for this round
        auto prefix = [&](int i) {         // sum of the first i counters
            long long s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        };
        for (int t = 0; t <= m; t++) {
            if (t > 0)
                for (int i = adds[t - 1].pos + 1; i <= n; i += i & -i)
                    tree[i] += adds[t - 1].amount;
            for (int i : at[t]) {
                long long have = prefix(goals[i].r + 1) - prefix(goals[i].l);
                if (have >= goals[i].need) hi[i] = t;
                else lo[i] = t + 1;
            }
        }
    }
}
