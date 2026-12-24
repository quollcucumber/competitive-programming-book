#pragma once
#include <bits/stdc++.h>
using namespace std;

// Ranks the vertices of a simple graph by degree and points every edge from the lower
// rank to the higher one. Every vertex then has at most sqrt(2m) outgoing edges.
struct DegreeOrder {
    int n;
    vector<vector<int>> adj, out;
    vector<int> rank;
    DegreeOrder(const vector<vector<int>>& g) : n(g.size()), adj(g), out(n), rank(n) {
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        stable_sort(order.begin(), order.end(),
                    [&](int a, int b) { return adj[a].size() < adj[b].size(); });
        for (int i = 0; i < n; i++) rank[order[i]] = i;
        for (int v = 0; v < n; v++)
            for (int u : adj[v]) if (rank[v] < rank[u]) out[v].push_back(u);
    }
    // Calls report(a, b, c) once per triangle, O(m sqrt m).
    template <class F> void triangles(F report) const {
        vector<int> stamp(n, -1);
        for (int a = 0; a < n; a++) {
            for (int b : out[a]) stamp[b] = a;
            for (int b : out[a]) for (int c : out[b]) if (stamp[c] == a) report(a, b, c);
        }
    }
    // Number of cycles with four vertices, O(m sqrt m).
    long long fourCycles() const {
        vector<int> cnt(n, 0);
        long long total = 0;
        for (int top = 0; top < n; top++) {     // top: highest rank on the cycle
            for (int mid : adj[top]) if (rank[mid] < rank[top])
                for (int far : adj[mid]) if (rank[far] < rank[top]) total += cnt[far]++;
            for (int mid : adj[top]) if (rank[mid] < rank[top])
                for (int far : adj[mid]) cnt[far] = 0;
        }
        return total;
    }
};
