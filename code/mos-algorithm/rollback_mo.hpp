#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mos-algorithm/mo.hpp"

// For each [l, r): the largest j - i with l <= i <= j < r and a[i] == a[j]
// (0 if no value repeats). Needs 0 <= a[i] < n.
vector<int> farthestEqual(const vector<int>& a, vector<MoQuery> qs) {
    int n = a.size(), B = max(1, (int)(n / sqrt(max<size_t>(qs.size(), 1))));
    sort(qs.begin(), qs.end(), [&](const MoQuery& x, const MoQuery& y) {
        return make_pair(x.l / B, x.r) < make_pair(y.l / B, y.r);
    });
    vector<int> first(n, -1), last(n, -1), ans(qs.size());  // -1: not in the window
    int block = -1, r = 0, edge = 0, best = 0;
    for (const MoQuery& q : qs) {
        if (q.l / B != block) {  // new block: start again from an empty window
            block = q.l / B;
            edge = r = min(n, (block + 1) * B);
            fill(first.begin(), first.end(), -1);
            fill(last.begin(), last.end(), -1);
            best = 0;
        }
        for (; r < q.r; r++) {   // permanent part: grow [edge, r)
            if (first[a[r]] == -1) first[a[r]] = r;
            last[a[r]] = r;
            best = max(best, r - first[a[r]]);
        }
        int cur = best, stop = min(edge, q.r);
        for (int i = stop - 1; i >= q.l; i--) {  // temporary part, right to left
            if (last[a[i]] == -1) last[a[i]] = i;
            cur = max(cur, last[a[i]] - i);
        }
        ans[q.id] = cur;
        for (int i = q.l; i < stop; i++)         // roll back
            if (last[a[i]] < edge) last[a[i]] = -1;
    }
    return ans;
}
