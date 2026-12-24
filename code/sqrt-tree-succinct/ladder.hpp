#pragma once
#include <bits/stdc++.h>
using namespace std;

// k-th ancestor of a vertex of a rooted tree in O(1) after O(n log n) preprocessing.
struct LevelAncestor {
    vector<int> depth, top, start;      // top[v]: first vertex of v's long path
    vector<int> ladder;                 // all ladders one after another
    vector<vector<int>> up;             // up[j][v]: the 2^j-th ancestor, or -1

    // parent[root] = -1. Any numbering of the vertices is allowed.
    LevelAncestor(const vector<int>& parent) {
        int n = parent.size();
        vector<vector<int>> child(n);
        vector<int> order, height(n, 1), heavy(n, -1);
        depth.assign(n, 0), top.assign(n, 0), start.assign(n, 0);
        for (int v = 0; v < n; v++)
            if (parent[v] == -1) order.push_back(v); else child[parent[v]].push_back(v);
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : child[order[i]])
                depth[c] = depth[order[i]] + 1, order.push_back(c);
        for (int i = n - 1; i > 0; i--) {                  // children before parents
            int v = order[i], p = parent[v];
            if (height[v] + 1 > height[p]) height[p] = height[v] + 1, heavy[p] = v;
        }
        up.push_back(parent);
        for (int j = 1; (1 << j) < n; j++) {
            up.push_back(vector<int>(n, -1));
            for (int v = 0; v < n; v++)
                if (up[j - 1][v] != -1) up[j][v] = up[j - 1][up[j - 1][v]];
        }
        for (int t : order) {
            if (parent[t] != -1 && heavy[parent[t]] == t) continue;    // not a path top
            vector<int> above;
            for (int v = parent[t]; v != -1 && (int)above.size() < height[t]; v = parent[v])
                above.push_back(v);
            ladder.insert(ladder.end(), above.rbegin(), above.rend());
            start[t] = ladder.size();                      // where t itself sits
            for (int v = t; v != -1; v = heavy[v]) top[v] = t, ladder.push_back(v);
        }
    }
    int kth(int v, int k) const {                      // -1 if there is no such ancestor
        if (k > depth[v]) return -1;
        if (k == 0) return v;
        int j = 31 - __builtin_clz(k);
        v = up[j][v], k -= 1 << j;                         // now height[v] > 2^j > k
        int t = top[v];
        return ladder[start[t] + depth[v] - depth[t] - k];
    }
};
