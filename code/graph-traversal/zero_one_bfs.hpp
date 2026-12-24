#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[u] holds pairs (v, w) with w equal to 0 or 1. Returns the smallest total weight
// of a path from s to each vertex, or INT_MAX if there is none.
vector<int> zeroOneBfs(const vector<vector<pair<int, int>>>& adj, int s) {
    vector<int> dist(adj.size(), INT_MAX);
    deque<pair<int, int>> dq;     // (distance when pushed, vertex)
    dist[s] = 0;
    dq.push_back({0, s});
    while (!dq.empty()) {
        auto [d, u] = dq.front();
        dq.pop_front();
        if (d != dist[u]) continue;  // a shorter way to u was found after this push
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                if (w == 0) dq.push_front({dist[v], v});
                else dq.push_back({dist[v], v});
            }
    }
    return dist;
}
