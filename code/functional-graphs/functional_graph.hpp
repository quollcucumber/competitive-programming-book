#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "functional-graphs/jump.hpp"

// Splits the graph v -> to[v] on vertices 0..n-1 into cycles and hanging trees.
struct FunctionalGraph {
    vector<int> depth;           // steps from v to its cycle, 0 on the cycle
    vector<int> entry;           // first cycle vertex reached from v
    vector<int> cycleId, pos;    // for cycle vertices: which cycle, and where on it
    vector<int> cycleLength;     // by cycleId
    Jumper jumper;

    FunctionalGraph(const vector<int>& to)
        : depth(to.size(), 0), entry(to.size(), -1), cycleId(to.size(), -1),
          pos(to.size(), 0), jumper(to, to.size()) {
        int n = to.size();
        vector<int> indeg(n, 0), order;
        for (int v = 0; v < n; v++) indeg[to[v]]++;
        for (int v = 0; v < n; v++) if (indeg[v] == 0) order.push_back(v);
        for (int i = 0; i < (int)order.size(); i++)      // peel leaves off
            if (--indeg[to[order[i]]] == 0) order.push_back(to[order[i]]);
        for (int s = 0; s < n; s++) {
            if (indeg[s] == 0 || cycleId[s] != -1) continue;
            int len = 0;
            for (int v = s; cycleId[v] == -1; v = to[v]) {
                cycleId[v] = cycleLength.size();
                pos[v] = len++;
                entry[v] = v;
            }
            cycleLength.push_back(len);
        }
        reverse(order.begin(), order.end());             // nearest to the cycle first
        for (int v : order) {
            depth[v] = depth[to[v]] + 1;
            entry[v] = entry[to[v]];
        }
    }
    int distance(int a, int b) const {  // steps from a to b, or -1
        if (cycleId[b] == -1) {         // b is in a tree: a must be above it
            int d = depth[a] - depth[b];
            return d >= 0 && jumper.jump(a, d) == b ? d : -1;
        }
        int e = entry[a];
        if (cycleId[e] != cycleId[b]) return -1;
        int len = cycleLength[cycleId[b]];
        return depth[a] + (pos[b] - pos[e] + len) % len;
    }
};
