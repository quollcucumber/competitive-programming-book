#pragma once
#include <bits/stdc++.h>
using namespace std;

// All weights must be > 0. Returns, for each vertex, the shortest distance from s
// (LLONG_MAX if unreachable) and the number of shortest paths modulo mod.
pair<vector<long long>, vector<long long>> countShortestPaths(
        const vector<vector<pair<int, long long>>>& adj, int s, long long mod) {
    int n = adj.size();
    vector<long long> dist(n, LLONG_MAX), ways(n, 0);
    using Entry = pair<long long, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> pq;
    dist[s] = 0;
    ways[s] = 1 % mod;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {           // strictly better: old paths are not shortest
                dist[v] = d + w;
                ways[v] = ways[u];
                pq.push({dist[v], v});
            } else if (d + w == dist[v]) {   // equally good: more paths, no new push
                ways[v] = (ways[v] + ways[u]) % mod;
            }
        }
    }
    return {dist, ways};
}
