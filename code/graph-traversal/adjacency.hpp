#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices are 0 .. n-1. adj[u] lists the neighbours of u.
// For a directed graph, keep only the first of the two push_back lines.
vector<vector<int>> buildAdjacency(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return adj;
}
