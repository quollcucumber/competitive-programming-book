#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[u] holds pairs (v, w), any weights. Returns the distances from s (LLONG_MAX if
// unreachable), or nothing if a negative cycle can be reached from s.
optional<vector<long long>> spfa(const vector<vector<pair<int, long long>>>& adj, int s) {
    int n = adj.size();
    vector<long long> dist(n, LLONG_MAX);
    vector<int> edgesUsed(n, 0);     // number of edges of the walk behind dist[v]
    vector<bool> waiting(n, false);  // is v in the queue now?
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    waiting[s] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        waiting[u] = false;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            edgesUsed[v] = edgesUsed[u] + 1;
            if (edgesUsed[v] >= n) return nullopt;
            if (!waiting[v]) q.push(v), waiting[v] = true;
        }
    }
    return dist;
}
