#pragma once
#include <bits/stdc++.h>
using namespace std;

// Values at points (x, y), 0 <= x < n. Values only grow. pts: all points ever raised.
struct SegmentOfFenwicks {
    static constexpr long long NONE = LLONG_MIN;
    int n;
    vector<vector<long long>> ys, t;      // t[i] is a Fenwick tree for prefix maxima

    SegmentOfFenwicks(int n, vector<pair<int, long long>> pts) : n(n), ys(2 * n), t(2 * n) {
        sort(pts.begin(), pts.end(), [](auto& a, auto& b) { return a.second < b.second; });
        for (auto [x, y] : pts)
            for (int i = x + n; i >= 1; i /= 2)
                if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
        for (int i = 0; i < 2 * n; i++) t[i].assign(ys[i].size() + 1, NONE);
    }
    void raise(int x, long long y, long long v) {
        for (int i = x + n; i >= 1; i /= 2) {
            int j = lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin() + 1;
            for (; j < (int)t[i].size(); j += j & -j) t[i][j] = max(t[i][j], v);
        }
    }
    long long inner(int i, long long y) const {
        long long best = NONE;
        int j = lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin();
        for (; j > 0; j -= j & -j) best = max(best, t[i][j]);
        return best;
    }
    // maximum over the points with l <= x < r and Y < y; NONE if there is none
    long long query(int l, int r, long long y) const {
        long long best = NONE;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) best = max(best, inner(l++, y));
            if (r & 1) best = max(best, inner(--r, y));
        }
        return best;
    }
};
