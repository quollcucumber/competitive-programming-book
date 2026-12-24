#pragma once
#include <bits/stdc++.h>
using namespace std;

// Maximum cardinality search on a simple graph. Returns a perfect elimination order,
// or an empty vector if the graph is not chordal (or has no vertices).
vector<int> perfectEliminationOrder(const vector<vector<int>>& adj) {
    int n = adj.size();
    vector<int> order, position(n, -1), seen(n, 0);   // seen: visited neighbours
    vector<vector<int>> bucket(n + 1);
    for (int v = 0; v < n; v++) bucket[0].push_back(v);
    for (int level = 0; (int)order.size() < n; ) {
        while (bucket[level].empty()) level--;
        int v = bucket[level].back();
        bucket[level].pop_back();
        if (position[v] != -1 || seen[v] != level) continue;  // outdated entry
        position[v] = order.size();
        order.push_back(v);
        for (int u : adj[v]) if (position[u] == -1) bucket[++seen[u]].push_back(u);
        level++;
    }
    // Check: the visited neighbours of v, except the last one p, must all touch p.
    vector<vector<int>> ask(n);
    for (int v : order) {
        int p = -1;
        for (int u : adj[v])
            if (position[u] < position[v] && (p == -1 || position[u] > position[p])) p = u;
        for (int u : adj[v])
            if (position[u] < position[v] && u != p) ask[p].push_back(u);
    }
    vector<int> stamp(n, -1);
    for (int p = 0; p < n; p++) {
        for (int u : adj[p]) stamp[u] = p;
        for (int u : ask[p]) if (stamp[u] != p) return {};
    }
    reverse(order.begin(), order.end());
    return order;
}

struct ChordalAnswers {
    vector<int> colour;          // an optimal colouring, colours 0, 1, ...
    int cliqueSize = 0;          // equals the number of colours
    vector<int> independentSet;  // a largest one
};
ChordalAnswers solveChordal(const vector<vector<int>>& adj, const vector<int>& order) {
    int n = adj.size();
    ChordalAnswers res;
    res.colour.assign(n, -1);
    vector<int> used(n + 1, -1);
    for (int i = n - 1; i >= 0; i--) {      // from the last eliminated to the first
        int v = order[i], c = 0;
        for (int u : adj[v]) if (res.colour[u] != -1) used[res.colour[u]] = v;
        while (used[c] == v) c++;
        res.colour[v] = c;
        res.cliqueSize = max(res.cliqueSize, c + 1);
    }
    vector<char> blocked(n, 0);
    for (int v : order) if (!blocked[v]) {  // greedy in elimination order
        res.independentSet.push_back(v);
        for (int u : adj[v]) blocked[u] = 1;
    }
    return res;
}
