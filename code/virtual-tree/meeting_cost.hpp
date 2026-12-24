#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "virtual-tree/virtual_tree.hpp"

// Smallest possible sum of distances from one vertex x to all keys, x anywhere in the tree.
// depth[v] = distance from the root to v (edge lengths >= 0).
long long meetingCost(const DfsLca& t, const vector<long long>& depth,
                      const vector<int>& keys) {
    VirtualTree vt = buildBySorting(t, keys);
    int m = vt.vertex.size(), k = keys.size();
    auto byPos = [&](int a, int b) { return t.pos[a] < t.pos[b]; };
    vector<int> below(m, 0);  // number of keys in the subtree of each virtual vertex
    for (int v : keys) {
        auto it = lower_bound(vt.vertex.begin(), vt.vertex.end(), v, byPos);
        below[it - vt.vertex.begin()]++;
    }
    long long cost = 0;
    for (int i = m - 1; i > 0; i--) {
        int p = vt.parent[i];
        cost += (depth[vt.vertex[i]] - depth[vt.vertex[p]]) * min(below[i], k - below[i]);
        below[p] += below[i];
    }
    return cost;
}
