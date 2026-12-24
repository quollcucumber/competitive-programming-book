#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[v] = sum of distances (in edges) from v to every vertex.
vector<long long> distanceSums(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> parent(n, -1), order{0};
    vector<long long> size(n, 1), sum(n, 0);
    for (int i = 0; i < n; i++)
        for (int w : adj[order[i]]) if (w != parent[order[i]]) {
            parent[w] = order[i];
            order.push_back(w);
        }
    for (int i = n - 1; i > 0; i--) {  // sum[v] = distances to its own subtree only
        int v = order[i], p = parent[v];
        size[p] += size[v];
        sum[p] += sum[v] + size[v];
    }
    for (int i = 1; i < n; i++) {      // sum[p] is final before its children need it
        int v = order[i];
        sum[v] = sum[parent[v]] - size[v] + (n - size[v]);
    }
    return sum;
}
