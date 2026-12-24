#pragma once
#include <bits/stdc++.h>
using namespace std;

// Rooted tree on 1..n. The edge from v to its parent is the leaf v of the cluster tree;
// above the root there is an extra edge to an extra vertex 0. Rule provides
//   Cluster edge(int v)                     the single edge above v
//   Cluster compress(Cluster a, Cluster b)  a above b, bottom of a = top of b
//   Cluster rake(Cluster a, Cluster b)      same top, the bottom of a is kept
template <class Rule> struct StaticTopTree {
    using Cluster = typename Rule::Cluster;
    struct Node {
        int left = 0, right = 0, up = 0, edges = 1;
        bool isRake = false;
        Cluster data;
    };
    Rule rule;
    vector<Node> t;                          // nodes 1..2n-1, the leaves are 1..n
    vector<int> heavy;                       // child with the largest subtree, or 0
    vector<vector<int>> light;               // all other children
    int top;                                 // the cluster that is the whole tree

    StaticTopTree(const vector<vector<int>>& adj, int root, Rule r)
        : rule(move(r)), t(adj.size()), heavy(adj.size()), light(adj.size()) {
        vector<int> order = {root}, parent(adj.size()), size(adj.size(), 1);
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : adj[order[i]])
                if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
        size[0] = 0;
        for (int i = order.size() - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            size[p] += size[v];
            if (size[v] > size[heavy[p]]) heavy[p] = v;
        }
        for (int v : order) {
            t[v].data = rule.edge(v);
            if (v != root && v != heavy[parent[v]]) light[parent[v]].push_back(v);
        }
        top = buildPath(root);
    }
    void pull(int x) {
        const Cluster &a = t[t[x].left].data, &b = t[t[x].right].data;
        t[x].data = t[x].isRake ? rule.rake(a, b) : rule.compress(a, b);
    }
    int join(int a, int b, bool isRake) {
        int x = t.size();
        t.emplace_back();
        t[x].left = a; t[x].right = b; t[x].isRake = isRake;
        t[x].edges = t[a].edges + t[b].edges;
        t[a].up = t[b].up = x;
        pull(x);
        return x;
    }
    // Joins the clusters c[l..r) in this order; heavy ones end up near the top.
    int balanced(const vector<int>& c, int l, int r, bool isRake) {
        if (r - l == 1) return c[l];
        int total = 0, before = t[c[l]].edges, m = l;
        for (int i = l; i < r; i++) total += t[c[i]].edges;
        while (2 * before < total) before += t[c[++m]].edges;   // c[m] covers the middle
        int cutAt = max(m, l + 1);
        int a = balanced(c, l, cutAt, isRake), b = balanced(c, cutAt, r, isRake);
        return join(a, b, isRake);
    }
    // The edge above v and everything below v.
    int buildPath(int v) {
        vector<int> path = {v};
        for (int u = v; heavy[u]; u = heavy[u]) {
            int item = heavy[u];
            if (!light[u].empty()) {
                vector<int> side;
                for (int c : light[u]) side.push_back(buildPath(c));
                item = join(item, balanced(side, 0, side.size(), true), true);
            }
            path.push_back(item);
        }
        return balanced(path, 0, path.size(), false);
    }
    void update(int v) {                     // after a change of what rule.edge(v) returns
        t[v].data = rule.edge(v);
        for (int x = t[v].up; x; x = t[x].up) pull(x);
    }
    const Cluster& all() const { return t[top].data; }
};
