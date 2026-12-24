#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long UNREACHED = LLONG_MAX;

struct ShortestPaths {
    vector<long long> dist;  // UNREACHED if there is no path from the start
    vector<int> parent;      // previous vertex on a shortest path, -1 if none
};

// adj[u] holds pairs (v, w) for edges u -> v of weight w >= 0. Start vertex s.
ShortestPaths dijkstra(const vector<vector<pair<int, long long>>>& adj, int s) {
    int n = adj.size();
    ShortestPaths res{vector<long long>(n, UNREACHED), vector<int>(n, -1)};
    using Entry = pair<long long, int>;  // (distance when pushed, vertex)
    priority_queue<Entry, vector<Entry>, greater<Entry>> pq;  // smallest on top
    res.dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != res.dist[u]) continue;  // outdated entry, u was improved since
        for (auto [v, w] : adj[u])
            if (d + w < res.dist[v]) {
                res.dist[v] = d + w;
                res.parent[v] = u;
                pq.push({d + w, v});
            }
    }
    return res;
}
