#pragma once
#include <bits/stdc++.h>
using namespace std;

// Maximum matching in any undirected graph, vertices 0..n-1.
// After solve(), mate[v] is the partner of v, or -1. Loops are ignored.
struct GeneralMatching {
    enum : char { UNSEEN, INNER, OUTER, DEAD };
    int n, clock = 0;
    vector<vector<int>> adj;
    vector<int> mate, from, base, stamp;
    vector<pair<int, int>> bridge;  // set when an inner vertex turns outer
    vector<char> label;
    queue<int> q;

    GeneralMatching(int n) : n(n), adj(n), mate(n, -1), from(n), base(n),
        stamp(n, 0), bridge(n), label(n, UNSEEN) {}
    void addEdge(int u, int v) { adj[u].push_back(v); adj[v].push_back(u); }

    int find(int v) {  // base of the blossom that contains v
        while (base[v] != v) v = base[v] = base[base[v]];
        return v;
    }
    int meet(int x, int y) {  // first common base above x and y
        for (clock++;; swap(x, y)) {
            if (x == -1) continue;
            if (stamp[x] == clock) return x;
            stamp[x] = clock;
            x = mate[x] == -1 ? -1 : find(from[mate[x]]);
        }
    }
    void shrinkSide(int a, int b, int top) {  // edge a-b closed a blossom, a's side
        for (int x = find(a); x != top; ) {
            int in = mate[x];
            label[in] = OUTER;
            bridge[in] = {a, b};
            q.push(in);
            base[x] = base[in] = top;
            x = find(from[in]);
        }
    }
    // Appends the path P(v), stopping at end. Both vertices are outer.
    void trace(int v, int end, vector<int>& path) {
        while (v != end) {
            path.push_back(v);
            auto [a, b] = bridge[v];
            if (a == -1) {                 // v was outer from the start
                path.push_back(mate[v]);
                v = from[mate[v]];
            } else {                       // go down to a, cross to b, go up from b
                int k = path.size();
                trace(a, mate[v], path);
                reverse(path.begin() + k, path.end());
                v = b;
            }
        }
        path.push_back(end);
    }
    bool search(int root) {
        for (int v = 0; v < n; v++) if (label[v] != DEAD) {
            label[v] = UNSEEN;
            base[v] = v;
            bridge[v] = {-1, -1};
        }
        q = {};
        q.push(root);
        label[root] = OUTER;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (label[v] == UNSEEN && mate[v] == -1) {  // free: augment
                    vector<int> path = {v};
                    trace(u, root, path);
                    for (int i = 0; i < (int)path.size(); i += 2) {
                        mate[path[i]] = path[i + 1];
                        mate[path[i + 1]] = path[i];
                    }
                    return true;
                }
                if (label[v] == UNSEEN) {                   // grow the tree
                    label[v] = INNER;
                    from[v] = u;
                    label[mate[v]] = OUTER;
                    q.push(mate[v]);
                } else if (label[v] == OUTER && find(u) != find(v)) {
                    int top = meet(find(u), find(v));       // odd cycle
                    shrinkSide(u, v, top);
                    shrinkSide(v, u, top);
                }
            }
        }
        for (char& l : label) if (l != UNSEEN) l = DEAD;    // never look here again
        return false;
    }
    int solve() {
        int size = 0;
        for (int v = 0; v < n; v++) if (mate[v] == -1) size += search(v);
        return size;
    }
};
