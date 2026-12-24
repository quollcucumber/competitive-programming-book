#pragma once
#include <bits/stdc++.h>
using namespace std;

// Directed graph. Returns the vertices in topological order. If the graph has a cycle,
// the result has fewer than n vertices: those on cycles or behind one are missing.
vector<int> topologicalOrder(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> need(n, 0), order;     // need[v] = incoming edges not yet removed
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) need[v]++;
    for (int v = 0; v < n; v++)
        if (need[v] == 0) order.push_back(v);
    for (int i = 0; i < (int)order.size(); i++)  // order itself serves as the queue
        for (int v : adj[order[i]])
            if (--need[v] == 0) order.push_back(v);
    return order;
}
