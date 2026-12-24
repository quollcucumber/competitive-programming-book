#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bipartite-matching/konig.hpp"

// succ[v] = heads of the edges leaving v in a DAG on 0..n-1.
// Fewest paths that contain every vertex exactly once.
vector<vector<int>> minPathCover(const vector<vector<int>>& succ) {
    int n = succ.size();
    HopcroftKarp g(n, n);                     // v on the left: exit, on the right: entry
    g.adj = succ;
    g.solve();
    vector<vector<int>> paths;
    for (int v = 0; v < n; v++) if (g.matchR[v] == -1) {   // nothing enters v
        paths.push_back({});
        for (int x = v; x != -1; x = g.matchL[x]) paths.back().push_back(x);
    }
    return paths;
}

// after[v] must list EVERY vertex reachable from v (not v itself).
// Largest set in which no vertex can reach another.
vector<int> maxAntichain(const vector<vector<int>>& after) {
    int n = after.size();
    HopcroftKarp g(n, n);
    g.adj = after;
    g.solve();
    Cover c = minVertexCover(g);
    vector<int> result;
    for (int v = 0; v < n; v++) if (!c.coverL[v] && !c.coverR[v]) result.push_back(v);
    return result;
}
