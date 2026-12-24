#pragma once
#include <bits/stdc++.h>
using namespace std;

// Lengauer-Tarjan for any directed graph, O(m log n).
// idom[root] = root, and idom[v] = -1 if root cannot reach v.
struct DominatorTree {
    vector<int> idom;
    vector<int> num, vertex, parent;    // DFS numbers, their inverse, DFS tree
    vector<int> semi, best, up, dom;    // everything below is indexed by DFS number

    void dfs(int v, const vector<vector<int>>& adj) {
        num[v] = vertex.size();
        vertex.push_back(v);
        for (int to : adj[v]) if (num[to] == -1) {
            parent.push_back(num[v]);   // to is about to get the next number
            dfs(to, adj);
        }
    }
    // Vertex with the smallest semi on the forest path from v up to,
    // but not including, the forest root. A root returns itself.
    int eval(int v) {
        if (up[v] == -1) return v;
        if (up[up[v]] != -1) {
            int b = eval(up[v]);
            if (semi[b] < semi[best[v]]) best[v] = b;
            up[v] = up[up[v]];
        }
        return best[v];
    }
    DominatorTree(const vector<vector<int>>& adj, int root) {
        int n = adj.size();
        idom.assign(n, -1);
        num.assign(n, -1);
        parent.push_back(-1);
        dfs(root, adj);
        int k = vertex.size();          // number of reachable vertices
        vector<vector<int>> pred(k), bucket(k);
        for (int v : vertex) for (int to : adj[v]) pred[num[to]].push_back(num[v]);
        semi.resize(k);
        iota(semi.begin(), semi.end(), 0);
        best = dom = semi;
        up.assign(k, -1);
        for (int w = k - 1; w > 0; w--) {
            for (int p : pred[w]) semi[w] = min(semi[w], semi[eval(p)]);
            bucket[semi[w]].push_back(w);
            up[w] = parent[w];          // w joins the forest
            for (int v : bucket[parent[w]]) {
                int u = eval(v);
                dom[v] = semi[u] < semi[v] ? u : semi[v];
            }
            bucket[parent[w]].clear();
        }
        for (int w = 1; w < k; w++)
            if (dom[w] != semi[w]) dom[w] = dom[dom[w]];
        for (int w = 0; w < k; w++) idom[vertex[w]] = vertex[dom[w]];
    }
};
