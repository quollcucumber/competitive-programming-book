#pragma once
#include <bits/stdc++.h>
using namespace std;

// Shortest round trip through all n cities. d[u][v] = length of the road u -> v, or INF.
// Returns (length, cities in order starting with 0). If there is no round trip: (INF, {}).
const long long INF = 1e17;

pair<long long, vector<int>> shortestTour(const vector<vector<long long>>& d) {
    int k = d.size() - 1;  // cities other than 0; city v+1 is bit v
    if (k == 0) return {0, {0}};
    // best[S*k + v]: start at city 0, visit exactly the set S, stand at v (v is in S)
    vector<long long> best((size_t)k << k, INF);
    for (int v = 0; v < k; v++) best[((size_t)1 << v) * k + v] = d[0][v + 1];
    for (int S = 1; S < 1 << k; S++)
        for (int v = 0; v < k; v++) {
            long long here = best[(size_t)S * k + v];
            if (here >= INF) continue;  // impossible, or v is not in S
            for (int u = 0; u < k; u++) {
                if (S >> u & 1) continue;
                long long& next = best[(size_t)(S | 1 << u) * k + u];
                next = min(next, here + d[v + 1][u + 1]);
            }
        }
    // Walk back: at each step find a last city that explains the value.
    int S = (1 << k) - 1, after = 0;  // after = the city visited after the set S
    long long total = INF;
    vector<int> tour;
    while (S) {
        int last = 0;
        auto via = [&](int v) { return best[(size_t)S * k + v] + d[v + 1][after]; };
        for (int v = 0; v < k; v++)
            if (via(v) < via(last)) last = v;
        if (after == 0) total = via(last);
        if (total >= INF) return {INF, {}};  // no round trip exists
        tour.push_back(last + 1);
        S ^= 1 << last;
        after = last + 1;
    }
    tour.push_back(0);
    reverse(tour.begin(), tour.end());
    return {total, tour};
}
