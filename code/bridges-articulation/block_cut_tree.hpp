#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[v]: neighbours of v in an undirected graph, vertices 0..n-1.
// blocks[b]: vertices of block b. An isolated vertex is a block by itself.
// tree: nodes 0..n-1 are the vertices, node n+b is block b. Each vertex is joined
// to every block containing it, so v is a cut vertex iff tree[v].size() >= 2.
struct BlockCutTree {
    const vector<vector<int>>& adj;
    vector<int> tin, low, open;  // open: visited vertices not yet closed off
    vector<vector<int>> blocks, tree;
    int timer = 0;

    BlockCutTree(const vector<vector<int>>& g)
        : adj(g), tin(g.size(), -1), low(g.size()), tree(g.size()) {
        for (int v = 0; v < (int)g.size(); v++) {
            if (tin[v] != -1) continue;
            dfs(v);
            open.pop_back();  // only the root v is left
            if (tree[v].empty()) addBlock({v});
        }
    }
    void addBlock(vector<int> vs) {
        int node = tree.size();
        tree.push_back(vs);
        for (int x : vs) tree[x].push_back(node);
        blocks.push_back(move(vs));
    }
    void dfs(int v) {
        tin[v] = low[v] = timer++;
        open.push_back(v);
        for (int u : adj[v]) {
            if (tin[u] != -1) {
                low[v] = min(low[v], tin[u]);
                continue;
            }
            dfs(u);
            low[v] = min(low[v], low[u]);
            if (low[u] < tin[v]) continue;
            vector<int> block = {v};  // v stays open: other blocks may need it
            while (block.back() != u) {
                block.push_back(open.back());
                open.pop_back();
            }
            addBlock(move(block));
        }
    }
};
