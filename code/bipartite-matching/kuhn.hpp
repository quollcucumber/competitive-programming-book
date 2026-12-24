#pragma once
#include <bits/stdc++.h>
using namespace std;

// adj[a] lists the right vertices (0..R-1) joined to left vertex a.
struct Kuhn {
    const vector<vector<int>>& adj;
    vector<int> partner;                      // partner[b] = left partner of b, or -1
    vector<int> seen;                         // seen[a] = last round that visited a
    Kuhn(const vector<vector<int>>& adj, int R)
        : adj(adj), partner(R, -1), seen(adj.size(), -1) {}

    bool findPartner(int a, int round) {
        if (seen[a] == round) return false;
        seen[a] = round;
        for (int b : adj[a]) if (partner[b] == -1) { partner[b] = a; return true; }
        for (int b : adj[a]) if (findPartner(partner[b], round)) {
            partner[b] = a;                   // the old partner has found another
            return true;
        }
        return false;
    }
    int solve() {
        int size = 0;
        for (int a = 0; a < (int)adj.size(); a++) size += findPartner(a, a);
        return size;
    }
};
