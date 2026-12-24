#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

// Directed graph on 0..n-1, s != t. Returns as many paths from s to t as possible
// such that no two share an edge or a vertex other than s and t.
vector<vector<int>> disjointPaths(int n, const vector<pair<int, int>>& edges,
                                  int s, int t) {
    Dinic net(2 * n);                         // v arrives at 2v and leaves from 2v+1
    for (int v = 0; v < n; v++) net.addEdge(2 * v, 2 * v + 1, 1);
    for (auto [u, v] : edges) net.addEdge(2 * u + 1, 2 * v, 1);
    net.maxFlow(2 * s + 1, 2 * t);            // starts after s's edge, ends before t's
    vector<vector<int>> follow(n), paths;
    for (int k = 0; k < (int)edges.size(); k++) {
        auto [u, v] = edges[k];
        if (net.flowOn(2 * (n + k)) > 0) follow[u].push_back(v);
    }
    for (int v : follow[s]) {
        vector<int> path = {s};
        for (; v != t; v = follow[v][0]) path.push_back(v);
        path.push_back(t);
        paths.push_back(path);
    }
    return paths;
}
