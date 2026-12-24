#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices are 0..n-1. Edge ids 2k and 2k+1 are the k-th edge and its reverse.
struct ScalingFlow {
    struct Edge { int to; long long cap; };   // cap = residual capacity
    vector<Edge> edges;
    vector<vector<int>> out;                  // out[v] = ids of edges leaving v
    vector<char> seen;
    ScalingFlow(int n) : out(n), seen(n) {}

    void addEdge(int u, int v, long long cap) {
        out[u].push_back(edges.size()); edges.push_back({v, cap});
        out[v].push_back(edges.size()); edges.push_back({u, 0});
    }
    // Looks for a path v -> t whose residual capacities are all >= step,
    // and sends as much as fits. limit = the smallest residual capacity so far.
    long long augment(int v, int t, long long limit, long long step) {
        if (v == t) return limit;
        seen[v] = 1;
        for (int id : out[v]) {
            auto [to, cap] = edges[id];
            if (cap < step || seen[to]) continue;
            if (long long sent = augment(to, t, min(limit, cap), step)) {
                edges[id].cap -= sent;
                edges[id ^ 1].cap += sent;    // allow this flow to be undone
                return sent;
            }
        }
        return 0;
    }
    long long maxFlow(int s, int t) {         // needs s != t
        long long total = 0;
        for (long long step = 1LL << 60; step > 0; step /= 2) {
            while (true) {
                fill(seen.begin(), seen.end(), 0);
                long long sent = augment(s, t, LLONG_MAX, step);
                if (sent == 0) break;
                total += sent;
            }
        }
        return total;
    }
};
