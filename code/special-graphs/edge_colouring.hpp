#pragma once
#include <bits/stdc++.h>
using namespace std;

// Properly colours the edges of a bipartite graph with D colours, D = largest degree.
// Edge i joins left vertex edges[i].first and right vertex edges[i].second.
// O(m (n + D)), where n = L + R.
vector<int> colourEdges(int L, int R, const vector<pair<int, int>>& edges) {
    vector<int> degree(L + R, 0), colour(edges.size());
    for (auto [a, b] : edges) degree[a]++, degree[L + b]++;
    int D = L + R ? *max_element(degree.begin(), degree.end()) : 0;
    vector<vector<int>> at(L + R, vector<int>(D, -1));  // at[v][c]: edge at v coloured c
    auto freeColour = [&](int v) {
        return int(find(at[v].begin(), at[v].end(), -1) - at[v].begin());
    };
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i].first, v = L + edges[i].second;
        int a = freeColour(u), b = freeColour(v);
        vector<int> path;               // edges coloured a, b, a, ... starting at v
        for (int x = v, c = a; a != b && at[x][c] != -1; c = a ^ b ^ c) {
            int e = at[x][c];
            path.push_back(e);
            x = edges[e].first + L + edges[e].second - x;   // the other end
        }
        for (int e : path)
            at[edges[e].first][colour[e]] = at[L + edges[e].second][colour[e]] = -1;
        for (int e : path) {
            colour[e] ^= a ^ b;         // swap a and b
            at[edges[e].first][colour[e]] = at[L + edges[e].second][colour[e]] = e;
        }
        colour[i] = a;                  // now a is free at both ends
        at[u][a] = at[v][a] = i;
    }
    return colour;
}
