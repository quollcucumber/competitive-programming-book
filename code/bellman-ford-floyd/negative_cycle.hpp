#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bellman-ford-floyd/bellman_ford.hpp"

// Vertices v0, v1, ..., vk of a cycle v0 -> v1 -> ... -> vk -> v0 of negative total
// weight anywhere in the graph, or an empty vector if there is none.
vector<int> negativeCycle(int n, const vector<Edge>& edges) {
    vector<long long> dist(n, 0);  // as if every vertex were a start
    vector<int> parent(n, -1);
    int last = -1;                 // some vertex improved in the current round
    for (int round = 1; round <= n; round++) {
        last = -1;
        for (auto [u, v, w] : edges)
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                last = v;
            }
        if (last == -1) return {};
    }
    for (int i = 0; i < n; i++) last = parent[last];  // now certainly on a cycle
    vector<int> cycle;
    int v = last;
    do {
        cycle.push_back(v);
        v = parent[v];
    } while (v != last);
    reverse(cycle.begin(), cycle.end());
    return cycle;
}
