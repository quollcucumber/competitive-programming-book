#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "dsu/dsu.hpp"

// Edges are removed one after another, in the order given by removal (a list of
// different edge indices). result[i] = number of components after the first i
// removals, for i = 0..removal.size().
vector<int> componentsDuringRemoval(int n, const vector<pair<int, int>>& edges,
                                    const vector<int>& removal) {
    DSU d(n);
    vector<char> removed(edges.size(), 0);
    for (int e : removal) removed[e] = 1;
    for (int e = 0; e < (int)edges.size(); e++)
        if (!removed[e]) d.unite(edges[e].first, edges[e].second);  // the final graph
    vector<int> result(removal.size() + 1);
    for (int i = removal.size(); i >= 0; i--) {
        result[i] = d.components;
        if (i > 0) {  // walk back in time: put the edge back
            auto [u, v] = edges[removal[i - 1]];
            d.unite(u, v);
        }
    }
    return result;
}
