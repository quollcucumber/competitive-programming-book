#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;  // vertices 0..n-1
    long long w;
};

struct Groups {
    vector<int> parent, size;
    Groups(int n) : parent(n), size(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int v) { return parent[v] == v ? v : parent[v] = find(parent[v]); }
    bool unite(int a, int b) {  // false if a and b were already together
        a = find(a), b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

// Indices of the chosen edges, by increasing weight. There are n - 1 of them
// if the graph is connected. Otherwise they form an MST of each component.
vector<int> kruskal(int n, const vector<Edge>& edges) {
    vector<int> order(edges.size()), chosen;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(),
         [&](int a, int b) { return edges[a].w < edges[b].w; });
    Groups groups(n);
    for (int i : order)
        if (groups.unite(edges[i].u, edges[i].v)) chosen.push_back(i);
    return chosen;
}
