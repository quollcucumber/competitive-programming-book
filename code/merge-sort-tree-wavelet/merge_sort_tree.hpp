#pragma once
#include <bits/stdc++.h>
using namespace std;

// Static array a[0..n-1]. Every node keeps the sorted list of its elements.
struct MergeSortTree {
    int n;
    vector<vector<int>> t;              // leaves are t[n..2n-1], children of x: 2x, 2x+1

    explicit MergeSortTree(const vector<int>& a) : n(a.size()), t(2 * n) {
        for (int i = 0; i < n; i++) t[n + i] = {a[i]};
        for (int x = n - 1; x >= 1; x--) {
            auto &L = t[2 * x], &R = t[2 * x + 1];
            merge(L.begin(), L.end(), R.begin(), R.end(), back_inserter(t[x]));
        }
    }

    // How many of a[l..r-1] are < v.
    int countLess(int l, int r, int v) const {
        int res = 0;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) res += below(l++, v);
            if (r & 1) res += below(--r, v);
        }
        return res;
    }
    int below(int x, int v) const {
        return lower_bound(t[x].begin(), t[x].end(), v) - t[x].begin();
    }
};
