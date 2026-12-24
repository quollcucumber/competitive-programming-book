#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "min-cost-flow/mcmf.hpp"

struct CostEdge { int u, v; long long cap, cost; };

// Cheapest circulation on 0..n-1. Negative costs and negative cycles are allowed.
// Returns the cost and the flow on each edge.
pair<long long, vector<long long>> minCostCirculation(int n, const vector<CostEdge>& es) {
    MinCostFlow net(n + 2);
    int s = n, t = n + 1;
    long long total = 0;
    vector<long long> extra(n, 0);            // inflow minus outflow after filling
    for (auto [u, v, cap, cost] : es) {
        if (cost >= 0) { net.addEdge(u, v, cap, cost); continue; }
        total += cap * cost;                  // fill it, then offer to take flow back
        extra[v] += cap;
        extra[u] -= cap;
        net.addEdge(v, u, cap, -cost);
    }
    for (int v = 0; v < n; v++) {
        if (extra[v] > 0) net.addEdge(s, v, extra[v], 0);
        if (extra[v] < 0) net.addEdge(v, t, -extra[v], 0);
    }
    total += net.solve(s, t).second;
    vector<long long> flow(es.size());
    for (size_t i = 0; i < es.size(); i++) {
        long long moved = net.flowOn(2 * i);
        flow[i] = es[i].cost >= 0 ? moved : es[i].cap - moved;
    }
    return {total, flow};
}
