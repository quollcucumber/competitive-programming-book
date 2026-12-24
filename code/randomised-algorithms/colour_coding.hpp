#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "randomised-algorithms/shuffle.hpp"

struct Edge { int u, v; long long w; };  // undirected, vertices 0..n-1, w >= 0

// The largest total weight of a path with exactly k different vertices (1 <= k), or -1 if
// none is found. Never too large; too small with probability at most (1 - k!/k^k)^trials.
long long heaviestPath(int n, const vector<Edge>& edges, int k, int trials) {
    long long answer = -1;
    vector<int> colour(n);
    while (trials--) {
        for (int& c : colour) c = randomInt(0, k - 1);
        // best[S][v]: heaviest path ending in v whose colours are exactly the set S,
        // each used once
        vector<vector<long long>> best(1 << k, vector<long long>(n, -1));
        for (int v = 0; v < n; v++) best[1 << colour[v]][v] = 0;
        for (int S = 1; S < 1 << k; S++) {
            auto extend = [&](int u, int v, long long w) {
                if (best[S][u] < 0 || S >> colour[v] & 1) return;
                long long& to = best[S | 1 << colour[v]][v];
                to = max(to, best[S][u] + w);
            };
            for (auto& e : edges) extend(e.u, e.v, e.w), extend(e.v, e.u, e.w);
        }
        for (long long x : best.back()) answer = max(answer, x);
    }
    return answer;
}
