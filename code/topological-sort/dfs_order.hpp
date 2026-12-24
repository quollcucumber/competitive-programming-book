#pragma once
#include <bits/stdc++.h>
using namespace std;

// Directed graph. After construction, exactly one of these holds:
//   cycle is empty and order is a topological order of all vertices, or
//   cycle = v0, v1, ..., vk with edges v0->v1->...->vk->v0.
struct DfsOrder {
    enum { UNSEEN, ACTIVE, DONE };     // ACTIVE = the call on this vertex is running
    const vector<vector<int>>& adj;
    vector<int> state, order, cycle, path;  // path = the active vertices, oldest first

    DfsOrder(const vector<vector<int>>& g) : adj(g), state(g.size(), UNSEEN) {
        for (int s = 0; s < (int)g.size() && cycle.empty(); s++)
            if (state[s] == UNSEEN) dfs(s);
        reverse(order.begin(), order.end());
        if (!cycle.empty()) order.clear();
    }
    void dfs(int u) {
        state[u] = ACTIVE;
        path.push_back(u);
        for (int v : adj[u]) {
            if (state[v] == UNSEEN) dfs(v);
            else if (state[v] == ACTIVE)    // u -> v closes a cycle
                cycle.assign(find(path.begin(), path.end(), v), path.end());
            if (!cycle.empty()) return;
        }
        path.pop_back();
        state[u] = DONE;
        order.push_back(u);            // everything reachable from u is already there
    }
};
