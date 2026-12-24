#pragma once
#include <bits/stdc++.h>
using namespace std;

// weight[u][v] >= 0 is the weight of edge u -> v, or NO_EDGE. O(n^2) time.
// Returns the distances from s, NO_EDGE for unreachable vertices.
const long long NO_EDGE = LLONG_MAX;

vector<long long> denseDijkstra(const vector<vector<long long>>& weight, int s) {
    int n = weight.size();
    vector<long long> dist(n, NO_EDGE);
    vector<bool> done(n, false);
    dist[s] = 0;
    for (int round = 0; round < n; round++) {
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!done[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (dist[u] == NO_EDGE) break;   // everything left is unreachable
        done[u] = true;
        for (int v = 0; v < n; v++)
            if (weight[u][v] != NO_EDGE)
                dist[v] = min(dist[v], dist[u] + weight[u][v]);
    }
    return dist;
}
