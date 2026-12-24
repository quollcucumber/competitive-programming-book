#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fixed graph. Change a vertex value; ask for the sum of a vertex's neighbours.
struct NeighbourSum {
    int n;
    vector<vector<int>> adj, heavyAdj;  // heavyAdj[v]: the heavy neighbours of v
    vector<long long> val, sum;         // sum[v] is kept up to date only for heavy v
    vector<char> heavy;
    NeighbourSum(const vector<vector<int>>& g, int edges)
        : n(g.size()), adj(g), heavyAdj(n), val(n), sum(n), heavy(n) {
        int limit = max(1, (int)sqrt(2.0 * edges));
        for (int v = 0; v < n; v++) heavy[v] = (int)adj[v].size() > limit;
        for (int v = 0; v < n; v++)
            for (int u : adj[v]) if (heavy[u]) heavyAdj[v].push_back(u);
    }
    void add(int v, long long x) {
        val[v] += x;
        for (int u : heavyAdj[v]) sum[u] += x;  // at most `limit` heavy vertices exist
    }
    long long query(int v) const {
        if (heavy[v]) return sum[v];
        long long res = 0;
        for (int u : adj[v]) res += val[u];     // at most `limit` neighbours
        return res;
    }
};
