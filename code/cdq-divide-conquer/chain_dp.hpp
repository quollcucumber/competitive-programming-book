#pragma once
#include <bits/stdc++.h>
using namespace std;

// Longest chain i1 < i2 < ... with x and y both strictly increasing along it.
// best[i] is the length of the longest chain that ends at i.
vector<int> longestChains(const vector<int>& x, vector<int> y) {
    int n = x.size();
    vector<int> ys = y, best(n, 1), order(n), tree(n + 1, 0);  // prefix maximum over y
    sort(ys.begin(), ys.end());
    for (int& v : y) v = lower_bound(ys.begin(), ys.end(), v) - ys.begin() + 1;
    iota(order.begin(), order.end(), 0);
    auto byX = [&](int i, int j) { return x[i] < x[j]; };

    auto solve = [&](auto&& self, int l, int r) -> void {
        if (r - l < 2) return;
        int m = (l + r) / 2, i = l;
        self(self, l, m);  // best[l..m) is final now, order[l..m) is sorted by x
        sort(order.begin() + m, order.begin() + r, byX);
        for (int j = m; j < r; j++) {
            int q = order[j];
            for (; i < m && x[order[i]] < x[q]; i++)
                for (int k = y[order[i]]; k <= n; k += k & -k)
                    tree[k] = max(tree[k], best[order[i]]);
            for (int k = y[q] - 1; k > 0; k -= k & -k) best[q] = max(best[q], tree[k] + 1);
        }
        while (i > l)
            for (int k = y[order[--i]]; k <= n; k += k & -k) tree[k] = 0;
        iota(order.begin() + m, order.begin() + r, m);  // back to index order
        self(self, m, r);
        inplace_merge(order.begin() + l, order.begin() + m, order.begin() + r, byX);
    };
    solve(solve, 0, n);
    return best;
}
