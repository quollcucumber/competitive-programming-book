#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

// Chooses x[0..n-1], each 0 or 1, to minimise a sum of costs. x[i] = 0 means that
// vertex i is on the source side. Costs may be negative.
struct TwoChoice {
    int n, s, t;
    long long fixed = 0;                      // part of the cost that is always paid
    vector<long long> diff;                   // diff[i] = cost(x[i]=1) - cost(x[i]=0)
    Dinic net;
    TwoChoice(int n) : n(n), s(n), t(n + 1), diff(n, 0), net(n + 2) {}

    void single(int i, long long cost0, long long cost1) {
        fixed += cost0;
        diff[i] += cost1 - cost0;
    }
    // Pay cAB when x[i] = A and x[j] = B. Needs c00 + c11 <= c01 + c10, i != j.
    void pairCost(int i, int j, long long c00, long long c01,
                  long long c10, long long c11) {
        fixed += c00;
        diff[i] += c10 - c00;
        diff[j] += c11 - c10;
        net.addEdge(i, j, c01 + c10 - c00 - c11);
    }
    pair<long long, vector<int>> solve() {    // call once, at the end
        for (int i = 0; i < n; i++) {
            if (diff[i] > 0) net.addEdge(s, i, diff[i]);     // cut when x[i] = 1
            if (diff[i] < 0) {
                fixed += diff[i];
                net.addEdge(i, t, -diff[i]);                 // cut when x[i] = 0
            }
        }
        long long best = fixed + net.maxFlow(s, t);
        vector<int> x(n);
        for (int i = 0; i < n; i++) x[i] = !net.onSourceSide(i);
        return {best, x};
    }
};
