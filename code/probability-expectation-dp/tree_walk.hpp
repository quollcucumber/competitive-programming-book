#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "inverse.hpp"

// Walk on a tree. In vertex v we stop with probability halt[v] (mod a prime); otherwise
// we move to a random neighbour. Expected number of moves from every vertex. O(n log mod).
// Some halt[v] must be non-zero; if n = 1, halt[0] must be 1.
vector<long long> treeWalk(const vector<vector<int>>& adj, const vector<long long>& halt,
                           long long mod) {
    int n = adj.size();
    vector<int> parent(n, -1), order{0};
    for (int k = 0; k < (int)order.size(); k++)
        for (int u : adj[order[k]])
            if (u != parent[order[k]]) parent[u] = order[k], order.push_back(u);
    vector<long long> a(n), b(n), e(n);              // E_v = a[v] + b[v] * E_parent(v)
    for (int k = n - 1; k >= 0; k--) {
        int v = order[k];
        long long go = (1 - halt[v] + mod) % mod, sumA = 0, sumB = 0;
        long long q = n == 1 ? 0 : go * inverse(adj[v].size(), mod) % mod;
        for (int u : adj[v])
            if (u != parent[v]) sumA += a[u], sumB += b[u];
        long long inv = inverse((1 - q * (sumB % mod) % mod + mod) % mod, mod);
        a[v] = (go + q * (sumA % mod)) % mod * inv % mod;
        b[v] = q * inv % mod;
    }
    for (int v : order) e[v] = (a[v] + (v ? b[v] * e[parent[v]] : 0)) % mod;
    return e;
}
