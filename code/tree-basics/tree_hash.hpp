#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "tree-basics/rooted.hpp"

using ull = unsigned long long;
const ull TREE_SEED = chrono::steady_clock::now().time_since_epoch().count();

ull scramble(ull x) {  // splitmix64 with a secret offset
    x += TREE_SEED + 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

// h[v] describes the shape of the subtree of v. The order of children does not matter.
vector<ull> subtreeHashes(const vector<vector<int>>& adj, int root) {
    RootedTree t(adj, root);
    vector<ull> h(adj.size(), 1);
    for (int i = (int)adj.size() - 1; i > 0; i--) {
        int v = t.order[i];
        h[t.parent[v]] += scramble(h[v]);  // arithmetic is modulo 2^64
    }
    return h;
}
