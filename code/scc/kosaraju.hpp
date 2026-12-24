#pragma once
#include <bits/stdc++.h>
using namespace std;

// Directed graph, vertices 0..n-1. comp[v] is the component of v. Components are
// numbered in topological order: an edge v -> u always has comp[v] <= comp[u].
struct Kosaraju {
    vector<vector<int>> out, in;
    vector<int> comp, finished;  // finished: vertices in order of finishing
    vector<char> seen;
    int count = 0;

    Kosaraju(const vector<vector<int>>& adj)
        : out(adj), in(adj.size()), comp(adj.size(), -1), seen(adj.size(), 0) {
        int n = adj.size();
        for (int v = 0; v < n; v++) for (int u : out[v]) in[u].push_back(v);
        for (int v = 0; v < n; v++) if (!seen[v]) visit(v);
        for (int i = n - 1; i >= 0; i--) {  // latest finish first
            if (comp[finished[i]] == -1) collect(finished[i], count++);
        }
    }
    void visit(int v) {
        seen[v] = 1;
        for (int u : out[v]) if (!seen[u]) visit(u);
        finished.push_back(v);
    }
    void collect(int v, int c) {  // walks edges backwards
        comp[v] = c;
        for (int u : in[v]) if (comp[u] == -1) collect(u, c);
    }
};
