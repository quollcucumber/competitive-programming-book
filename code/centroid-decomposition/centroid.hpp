#pragma once
#include <bits/stdc++.h>
using namespace std;

// Weighted tree on vertices 0..n-1: adj[v] holds pairs (neighbour, length).
using WeightedTree = vector<vector<pair<int, long long>>>;

// Calls handle(c, parts) once for every centroid c, in the tree that is left at that time.
// parts[i] lists (vertex, distance to c) for the i-th piece hanging off c.
template <class F> void centroidDecompose(const WeightedTree& adj, F handle) {
    int n = adj.size();
    vector<int> parent(n), size(n);
    vector<char> removed(n, 0);

    // All vertices reachable from start without entering a removed vertex.
    // Parents come before children. avoid is a neighbour we came from, or -1.
    auto collect = [&](int start, int avoid, long long d) {
        vector<pair<int, long long>> list = {{start, d}};
        parent[start] = avoid;
        for (int i = 0; i < (int)list.size(); i++) {
            auto [v, dv] = list[i];
            for (auto [to, len] : adj[v]) if (to != parent[v] && !removed[to]) {
                parent[to] = v;
                list.push_back({to, dv + len});
            }
        }
        return list;
    };

    vector<int> todo;                                // one vertex of each waiting tree
    if (n > 0) todo.push_back(0);
    while (!todo.empty()) {
        int start = todo.back(); todo.pop_back();
        auto tree = collect(start, -1, 0);
        int total = tree.size(), c = -1;
        for (int i = total - 1; i >= 0; i--) size[tree[i].first] = 1;
        for (int i = total - 1; i >= 0; i--) {       // children before parents
            int v = tree[i].first;
            if (2 * size[v] >= total) { c = v; break; }
            size[parent[v]] += size[v];
        }
        vector<vector<pair<int, long long>>> parts;
        for (auto [to, len] : adj[c])
            if (!removed[to]) parts.push_back(collect(to, c, len));
        handle(c, parts);
        removed[c] = 1;
        for (auto& part : parts) todo.push_back(part[0].first);
    }
}
