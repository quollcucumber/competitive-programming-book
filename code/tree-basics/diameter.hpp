#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-basics/rooted.hpp"

// Vertices of one longest path, in order. The diameter is (length of the result) - 1 edges.
vector<int> diameterPath(const vector<vector<int>>& adj) {
    int a = RootedTree(adj, 0).order.back();  // BFS reaches a farthest vertex last
    RootedTree t(adj, a);
    vector<int> path;
    for (int v = t.order.back(); v != -1; v = t.parent[v]) path.push_back(v);
    return path;
}

// The one or two vertices whose largest distance to any vertex is smallest.
vector<int> centres(const vector<vector<int>>& adj) {
    vector<int> path = diameterPath(adj);
    int d = (int)path.size() - 1;
    if (d % 2 == 0) return {path[d / 2]};
    return {path[d / 2], path[d / 2 + 1]};
}
