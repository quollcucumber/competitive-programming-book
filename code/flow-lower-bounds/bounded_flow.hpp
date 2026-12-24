#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

// Edges carry between lo and hi units. Build one object per question and call
// exactly one of its functions circulation, feasible, maxFlow, minFlow.
struct BoundedFlow {
    int n, S, T;                              // S and T are the helper vertices
    Dinic net;
    vector<long long> low, extra;             // extra[v] = forced inflow - forced outflow
    BoundedFlow(int n) : n(n), S(n), T(n + 1), net(n + 2), extra(n, 0) {}

    void addEdge(int u, int v, long long lo, long long hi) {   // 0 <= lo <= hi
        net.addEdge(u, v, hi - lo);
        low.push_back(lo);
        extra[v] += lo;
        extra[u] -= lo;
    }
    long long flowOn(int k) const { return low[k] + net.flowOn(2 * k); }

    bool circulation() {
        long long need = 0;
        for (int v = 0; v < n; v++) {
            if (extra[v] > 0) { net.addEdge(S, v, extra[v]); need += extra[v]; }
            if (extra[v] < 0) net.addEdge(v, T, -extra[v]);
        }
        return net.maxFlow(S, T) == need;
    }
    // Some flow from s to t within the bounds: its value, or nullopt if there is none.
    optional<long long> feasible(int s, int t) {
        int back = net.addEdge(t, s, LLONG_MAX / 4);
        if (!circulation()) return nullopt;
        long long value = net.flowOn(back);
        net.edges[back].cap = net.edges[back ^ 1].cap = 0;     // take the edge out again
        return value;
    }
    optional<long long> maxFlow(int s, int t) {
        auto value = feasible(s, t);
        if (value) *value += net.maxFlow(s, t);
        return value;
    }
    // The value is outflow minus inflow at s, and it can be negative
    // if edges into s or out of t allow it.
    optional<long long> minFlow(int s, int t) {
        auto value = feasible(s, t);
        if (value) *value -= net.maxFlow(t, s);
        return value;
    }
};
