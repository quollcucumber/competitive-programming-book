#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int from, to;
    long long weight;
};
const long long INF = LLONG_MAX, MINUS_INF = LLONG_MIN;

// Shortest distances from s in a directed graph with any weights. INF: not reachable.
// MINUS_INF: there are arbitrarily short walks. Needs n * m * max|weight| < 9e18.
vector<long long> bellmanFord(int n, const vector<Edge>& edges, int s) {
    vector<long long> dist(n, INF);
    dist[s] = 0;
    for (int round = 1; round <= 2 * n; round++) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] == INF || dist[v] == MINUS_INF) continue;
            if (dist[u] != MINUS_INF && dist[u] + w >= dist[v]) continue;
            // From round n on, an improvement proves that a negative cycle is involved.
            dist[v] = (round >= n || dist[u] == MINUS_INF) ? MINUS_INF : dist[u] + w;
            changed = true;
        }
        if (!changed) break;
    }
    return dist;
}
