#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[u] holds pairs (v, w); each undirected edge is stored at both ends.
// Grows a tree from vertex 0. Returns its weight and the parent of each vertex.
// parent is -1 for vertex 0 and for vertices that cannot be reached from it.
pair<long long, vector<int>> primHeap(
        const vector<vector<pair<int, long long>>>& adj) {
    int n = adj.size();
    vector<int> parent(n, -1);
    vector<bool> inTree(n, false);
    long long total = 0;
    using Entry = tuple<long long, int, int>;  // weight, new vertex, its parent
    priority_queue<Entry, vector<Entry>, greater<Entry>> pq;
    if (n > 0) pq.push({0, 0, -1});
    while (!pq.empty()) {
        auto [w, u, p] = pq.top();
        pq.pop();
        if (inTree[u]) continue;  // the edge no longer leaves the tree
        inTree[u] = true;
        parent[u] = p;
        total += w;
        for (auto [v, c] : adj[u])
            if (!inTree[v]) pq.push({c, v, u});
    }
    return {total, parent};
}
