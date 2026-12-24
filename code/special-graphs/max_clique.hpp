#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest clique by branch and bound. The colouring gives the bound.
template <int N> struct MaxClique {
    int n;
    vector<bitset<N>> adj;
    vector<int> best, current;
    MaxClique(int n) : n(n), adj(n) {}
    void addEdge(int u, int v) { if (u != v) adj[u][v] = adj[v][u] = 1; }
    vector<int> solve() {
        bitset<N> all;
        for (int v = 0; v < n; v++) all[v] = 1;
        best.clear();
        expand(all);
        return best;
    }
private:
    void expand(bitset<N> cand) {
        if (cand.none()) {
            if (current.size() > best.size()) best = current;
            return;
        }
        vector<int> order, bound;   // bound[i]: colours used on order[0..i]
        int colours = 0;
        for (auto left = cand; left.any(); ) {
            colours++;
            for (auto q = left; q.any(); ) {        // one independent set
                int v = q._Find_first();
                q &= ~adj[v];
                q[v] = 0;
                left[v] = 0;
                order.push_back(v);
                bound.push_back(colours);
            }
        }
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            if (current.size() + bound[i] <= best.size()) return;
            int v = order[i];
            current.push_back(v);
            expand(cand & adj[v]);
            current.pop_back();
            cand[v] = 0;
        }
    }
};
