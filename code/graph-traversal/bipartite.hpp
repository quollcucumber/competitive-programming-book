#pragma once
#include <bits/stdc++.h>
using namespace std;

// Undirected graph. Returns a colour 0 or 1 for each vertex so that every edge joins
// different colours, or an empty optional if no such colouring exists.
optional<vector<int>> twoColour(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> colour(n, -1);
    for (int s = 0; s < n; s++) {
        if (colour[s] != -1) continue;
        colour[s] = 0;            // free choice, once per component
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (colour[v] == -1) {
                    colour[v] = 1 - colour[u];
                    q.push(v);
                } else if (colour[v] == colour[u]) {
                    return nullopt;
                }
            }
        }
    }
    return colour;
}
