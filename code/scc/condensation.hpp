#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "scc/tarjan.hpp"

// dag[c]: components reached from c by one edge, without repeats or loops.
vector<vector<int>> condensation(const vector<vector<int>>& adj, const SCC& s) {
    vector<vector<int>> dag(s.count);
    for (int v = 0; v < (int)adj.size(); v++)
        for (int u : adj[v])
            if (s.comp[v] != s.comp[u]) dag[s.comp[v]].push_back(s.comp[u]);
    for (auto& row : dag) {
        sort(row.begin(), row.end());
        row.erase(unique(row.begin(), row.end()), row.end());
    }
    return dag;
}

// For every vertex v, the smallest value[u] over all u reachable from v (v included).
vector<int> smallestReachable(const vector<vector<int>>& adj, const vector<int>& value) {
    SCC s(adj);
    auto dag = condensation(adj, s);
    vector<int> best(s.count, INT_MAX), answer(adj.size());
    for (int v = 0; v < (int)adj.size(); v++)
        best[s.comp[v]] = min(best[s.comp[v]], value[v]);
    for (int c = s.count - 1; c >= 0; c--)  // later components are ready first
        for (int d : dag[c]) best[c] = min(best[c], best[d]);
    for (int v = 0; v < (int)adj.size(); v++) answer[v] = best[s.comp[v]];
    return answer;
}
