#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "global-min-cut/undirected_flow.hpp"

// Gusfield's construction with n - 1 maximum flows. The result is a tree on the same
// vertices: v > 0 is joined to parent[v] by an edge of weight cut[v].
struct CutTree { vector<int> parent; vector<long long> cut; };

CutTree gomoryHu(int n, UndirectedFlow& net) {
    CutTree tree{vector<int>(n, 0), vector<long long>(n, 0)};
    auto& [parent, cut] = tree;
    for (int s = 1; s < n; s++) {
        int t = parent[s];
        long long f = net.maxFlow(s, t);
        auto onSideOfS = [&](int v) { return net.level[v] >= 0; };
        for (int v = 0; v < n; v++)
            if (v != s && parent[v] == t && onSideOfS(v)) parent[v] = s;
        if (onSideOfS(parent[t])) {   // t's own tree edge leaves from s's part
            parent[s] = parent[t];
            parent[t] = s;
            cut[s] = cut[t];
            cut[t] = f;
        } else {
            cut[s] = f;
        }
    }
    return tree;
}
