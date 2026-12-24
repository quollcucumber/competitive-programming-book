#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "top-trees/static_top_tree.hpp"

// Largest total weight of a set of vertices without two neighbours. Weights >= 0.
struct IndependentSetRule {
    static constexpr long long NO = -1e18;
    using Cluster = array<array<long long, 2>, 2>;      // [top taken?][bottom taken?]
    vector<long long> weight;                           // index 0 unused

    Cluster edge(int v) const { return {{{0, weight[v]}, {0, NO}}}; }
    Cluster compress(const Cluster& a, const Cluster& b) const {
        Cluster h;
        for (int i : {0, 1}) for (int j : {0, 1})
            h[i][j] = max({NO, a[i][0] + b[0][j], a[i][1] + b[1][j]});
        return h;
    }
    Cluster rake(const Cluster& a, const Cluster& b) const {
        Cluster h;
        for (int i : {0, 1}) for (int j : {0, 1})
            h[i][j] = max(NO, a[i][j] + max(b[i][0], b[i][1]));
        return h;
    }
    static long long answer(const Cluster& c) { return max(c[0][0], c[0][1]); }
};
