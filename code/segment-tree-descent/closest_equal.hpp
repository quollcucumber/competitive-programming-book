#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "segment-tree/segtree.hpp"

struct MinInt {
    using T = int;
    static T e() { return INT_MAX; }
    static T op(T a, T b) { return min(a, b); }
};

// For each query [l, r) (half-open): the smallest j - i with l <= i < j < r and
// a[i] == a[j], or INT_MAX if there is none. Needs 0 <= a[i] < n.
vector<int> closestEqual(const vector<int>& a, const vector<pair<int, int>>& queries) {
    int n = a.size();
    vector<vector<int>> endingAt(n + 1);
    for (int q = 0; q < (int)queries.size(); q++) endingAt[queries[q].second].push_back(q);
    SegTree<MinInt> gap(vector<int>(n, INT_MAX));  // gap[i] = distance to the next equal
    vector<int> last(n, -1), ans(queries.size(), INT_MAX);
    for (int j = 0; j < n; j++) {
        if (last[a[j]] != -1) gap.set(last[a[j]], j - last[a[j]]);
        last[a[j]] = j;
        for (int q : endingAt[j + 1]) ans[q] = gap.query(queries[q].first, j + 1);
    }
    return ans;
}
