#pragma once
#include <bits/stdc++.h>
using namespace std;

struct BfsResult {
    vector<int> dist;    // edges on a shortest path from the nearest source, -1 if none
    vector<int> parent;  // previous vertex on that path, -1 for sources and unreached
};

// Works for directed and undirected graphs. All sources start at distance 0.
BfsResult bfs(const vector<vector<int>>& adj, const vector<int>& sources) {
    int n = adj.size();
    BfsResult res{vector<int>(n, -1), vector<int>(n, -1)};
    queue<int> q;
    for (int s : sources)
        if (res.dist[s] == -1) {  // the same source may be listed twice
            res.dist[s] = 0;
            q.push(s);
        }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u])
            if (res.dist[v] == -1) {
                res.dist[v] = res.dist[u] + 1;
                res.parent[v] = u;
                q.push(v);
            }
    }
    return res;
}

// Vertices from a source to t, in walking order. Empty if t was not reached.
vector<int> pathTo(const BfsResult& res, int t) {
    if (res.dist[t] == -1) return {};
    vector<int> path;
    for (int v = t; v != -1; v = res.parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}
