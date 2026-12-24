#pragma once
#include <bits/stdc++.h>
using namespace std;

// w is a symmetric matrix of weights >= 0 with a zero diagonal, and n >= 2.
// Returns the weight of a global minimum cut and the vertices on one side of it.
pair<long long, vector<int>> stoerWagner(vector<vector<long long>> w) {
    int n = w.size();
    vector<vector<int>> group(n);  // original vertices merged into each vertex
    for (int v = 0; v < n; v++) group[v] = {v};
    vector<int> alive(n);
    iota(alive.begin(), alive.end(), 0);
    pair<long long, vector<int>> best = {LLONG_MAX, {}};
    while (alive.size() > 1) {
        vector<long long> pull(n, 0);  // weight from each vertex to the set A
        vector<char> inA(n, 0);
        int s = -1, t = -1;            // the last two vertices to enter A
        for (size_t step = 0; step < alive.size(); step++) {
            int v = 0;
            long long most = -1;
            for (int u : alive) if (!inA[u] && pull[u] > most) most = pull[u], v = u;
            inA[v] = 1;
            s = t;
            t = v;
            for (int u : alive) if (!inA[u]) pull[u] += w[v][u];
        }
        if (pull[t] < best.first) best = {pull[t], group[t]};
        for (int u : alive) if (u != s) w[s][u] = w[u][s] = w[s][u] + w[t][u];
        group[s].insert(group[s].end(), group[t].begin(), group[t].end());
        alive.erase(find(alive.begin(), alive.end(), t));
    }
    return best;
}
