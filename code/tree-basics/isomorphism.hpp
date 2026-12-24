#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-basics/centroid.hpp"

// Exact shape numbers. Share one ShapeTable between all the trees you want to compare.
struct ShapeTable {
    map<vector<int>, int> id;  // sorted child numbers -> number of this shape
    int rooted(const vector<vector<int>>& adj, int root) {
        RootedTree t(adj, root);
        vector<vector<int>> kids(adj.size());
        int number = -1;
        for (int i = (int)adj.size() - 1; i >= 0; i--) {
            int v = t.order[i];
            sort(kids[v].begin(), kids[v].end());
            number = id.emplace(kids[v], (int)id.size()).first->second;  // new or old
            if (i > 0) kids[t.parent[v]].push_back(number);
        }
        return number;  // the root is handled last
    }
    // Equal results for two trees <=> they are isomorphic as unrooted trees.
    vector<int> unrooted(const vector<vector<int>>& adj) {
        vector<int> result;
        for (int c : centroids(adj)) result.push_back(rooted(adj, c));
        sort(result.begin(), result.end());
        return result;
    }
};
