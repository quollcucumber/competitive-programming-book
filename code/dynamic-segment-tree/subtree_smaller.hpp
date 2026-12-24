#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "dynamic-segment-tree/count_forest.hpp"

// parent[0] = -1 and parent[v] < v otherwise. value[v] is in [0, C).
// result[v] = number of vertices u in the subtree of v with value[u] < value[v].
vector<long long> smallerInSubtree(const vector<int>& parent, const vector<int>& value,
                                   int C) {
    int n = parent.size();
    CountForest f(C);
    vector<int> root(n);
    vector<long long> result(n);
    for (int v = 0; v < n; v++) root[v] = f.single(value[v]);
    for (int v = n - 1; v >= 0; v--) {        // every child comes before its parent
        result[v] = f.countLess(root[v], value[v]);
        if (v > 0) root[parent[v]] = f.merge(root[parent[v]], root[v]);
    }
    return result;
}
