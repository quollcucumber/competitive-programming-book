#pragma once
#include <bits/stdc++.h>
using namespace std;

// Same queries as a merge sort tree, but only one binary search per query.
struct CascadingTree {
    int n;
    vector<int> all;                    // all elements, sorted
    vector<vector<int>> fromLeft;       // fromLeft[x][i]: how many of the first i elements
                                        // of node x's sorted list come from its left child

    explicit CascadingTree(const vector<int>& a) : n(a.size()), fromLeft(4 * n + 1) {
        if (n) all = build(1, 0, n, a);
    }
    vector<int> build(int x, int lo, int hi, const vector<int>& a) {
        if (hi - lo == 1) return {a[lo]};
        int mid = (lo + hi) / 2;
        vector<int> L = build(2 * x, lo, mid, a), R = build(2 * x + 1, mid, hi, a), m;
        size_t i = 0, j = 0;
        fromLeft[x].push_back(0);
        while (i < L.size() || j < R.size()) {
            if (j == R.size() || (i < L.size() && L[i] <= R[j])) m.push_back(L[i++]);
            else m.push_back(R[j++]);
            fromLeft[x].push_back(i);
        }
        return m;
    }

    int countLess(int l, int r, int v) const {
        if (l >= r) return 0;
        int c = lower_bound(all.begin(), all.end(), v) - all.begin();
        return walk(1, 0, n, l, r, c);
    }
    // c = how many elements of node x are < v
    int walk(int x, int lo, int hi, int l, int r, int c) const {
        if (r <= lo || hi <= l || c == 0) return 0;
        if (l <= lo && hi <= r) return c;
        int mid = (lo + hi) / 2, cl = fromLeft[x][c];
        return walk(2 * x, lo, mid, l, r, cl) + walk(2 * x + 1, mid, hi, l, r, c - cl);
    }
};
