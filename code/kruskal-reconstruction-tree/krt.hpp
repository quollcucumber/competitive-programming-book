#pragma once
#include <bits/stdc++.h>
using namespace std;

struct WeightedEdge { long long w; int u, v; };

// Leaves are the graph vertices 0..n-1, inner nodes are n, n+1, ... in order of creation.
struct ReconstructionTree {
    int n;
    vector<long long> weight;                        // weight[x] of an inner node x
    vector<int> pos, first, last;  // leaves below x: positions [first, last)
    vector<vector<int>> up;  // up[k][x] = 2^k steps up, stops at root

    ReconstructionTree(int n_, vector<WeightedEdge> edges) : n(n_), weight(n, LLONG_MIN) {
        sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a.w < b.w; });
        vector<int> dsu(n), parent(n);
        vector<array<int, 2>> child(n, {-1, -1});
        iota(dsu.begin(), dsu.end(), 0);
        iota(parent.begin(), parent.end(), 0);
        auto find = [&](int x) {                     // root of x's tree so far
            while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
            return x;
        };
        for (auto& e : edges) {
            int a = find(e.u), b = find(e.v), x = weight.size();
            if (a == b) continue;
            weight.push_back(e.w);
            child.push_back({a, b});
            dsu.push_back(x); parent.push_back(x);
            dsu[a] = dsu[b] = parent[a] = parent[b] = x;
        }
        int total = weight.size();
        first.assign(total, 0); last.assign(total, 0); pos.assign(n, 0);
        vector<int> leaves(total, 1);
        for (int x = n; x < total; x++)
            leaves[x] = leaves[child[x][0]] + leaves[child[x][1]];
        int start = 0;
        for (int x = total - 1; x >= 0; x--) {       // parents before children
            if (parent[x] == x) first[x] = start, start += leaves[x];
            last[x] = first[x] + leaves[x];
            if (x < n) { pos[x] = first[x]; continue; }
            first[child[x][0]] = first[x];
            first[child[x][1]] = first[x] + leaves[child[x][0]];
        }
        up = {parent};
        for (int k = 0; (2 << k) < total; k++) {
            up.push_back(parent);
            for (int x = 0; x < total; x++) up[k + 1][x] = up[k][up[k][x]];
        }
    }

    // The node whose leaves are the vertices reachable from v by edges of weight <= w.
    int component(int v, long long w) const {
        for (int k = up.size() - 1; k >= 0; k--) if (weight[up[k][v]] <= w) v = up[k][v];
        return v;
    }
    // Smallest possible largest edge on a path from u to v, u != v. LLONG_MAX if none.
    long long bottleneck(int u, int v) const {
        auto contains = [&](int x) { return first[x] <= pos[v] && pos[v] < last[x]; };
        for (int k = up.size() - 1; k >= 0; k--) if (!contains(up[k][u])) u = up[k][u];
        return contains(up[0][u]) ? weight[up[0][u]] : LLONG_MAX;
    }
};
