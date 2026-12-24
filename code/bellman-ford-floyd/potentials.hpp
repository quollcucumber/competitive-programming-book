#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bellman-ford-floyd/bellman_ford.hpp"

// An edge (u, v, w) stands for the constraint x[v] - x[u] <= w. Returns numbers
// x[0..n-1] <= 0 that satisfy all constraints, or nothing if that is impossible.
optional<vector<long long>> potentials(int n, const vector<Edge>& edges) {
    vector<long long> x(n, 0);
    for (int round = 1; round <= n; round++) {
        bool changed = false;
        for (auto [u, v, w] : edges)
            if (x[u] + w < x[v]) {
                x[v] = x[u] + w;
                changed = true;
            }
        if (!changed) return x;
    }
    return nullopt;  // still changing in round n: negative cycle
}
