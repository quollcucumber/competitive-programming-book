#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "delaunay-voronoi/delaunay.hpp"

// Edges of a Euclidean minimum spanning tree, as pairs of indices into d.p.
vector<pair<int, int>> euclideanMST(const Delaunay& d) {
    auto e = d.edges();
    sort(e.begin(), e.end(), [&](auto a, auto b) {
        return dist2(d.p[a.first], d.p[a.second]) < dist2(d.p[b.first], d.p[b.second]);
    });
    vector<int> up(d.p.size());
    iota(up.begin(), up.end(), 0);
    auto root = [&](int v) {
        while (up[v] != v) v = up[v] = up[up[v]];
        return v;
    };
    vector<pair<int, int>> tree;
    for (auto [u, v] : e) {
        int a = root(u), b = root(v);
        if (a != b) up[a] = b, tree.push_back({u, v});
    }
    return tree;
}
