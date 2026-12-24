#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "centroid-decomposition/centroid.hpp"

// For every vertex v: its centroid ancestors from the top one down to v itself.
struct CentroidTree {
    struct Step { int c, child; long long dist; };   // child = next centroid, -1 at the end
    vector<vector<Step>> up;

    CentroidTree(const WeightedTree& adj) : up(adj.size()) {
        centroidDecompose(adj, [&](int c, auto& parts) {
            up[c].push_back({c, -1, 0});
            for (auto& part : parts) for (auto [v, d] : part) up[v].push_back({c, -1, d});
        });
        for (auto& list : up)
            for (int i = 0; i + 1 < (int)list.size(); i++) list[i].child = list[i + 1].c;
    }
};
