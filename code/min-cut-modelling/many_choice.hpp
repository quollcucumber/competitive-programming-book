#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

struct Gap { int i, j; long long w; };        // pay w * max(0, x[i] - x[j]), w >= 0

// x[i] ranges over 0..k-1 and costs cost[i][x[i]] (any sign). Returns the least total.
long long bestLevels(const vector<vector<long long>>& cost, const vector<Gap>& gaps) {
    int n = cost.size(), k = n ? cost[0].size() : 1, s = n * k, t = s + 1;
    const long long INF = LLONG_MAX / 4;
    // node(i, v) is on the source side exactly when x[i] >= v
    auto node = [&](int i, int v) { return v == 0 ? s : v == k ? t : i * k + v; };
    Dinic net(n * k + 2);
    long long fixed = 0;
    for (int i = 0; i < n; i++) {
        long long low = *min_element(cost[i].begin(), cost[i].end());
        fixed += low;
        for (int v = 0; v < k; v++)           // cutting this edge means x[i] = v
            net.addEdge(node(i, v), node(i, v + 1), cost[i][v] - low);
        for (int v = 1; v + 1 < k; v++) net.addEdge(node(i, v + 1), node(i, v), INF);
    }
    for (auto [i, j, w] : gaps)
        for (int v = 1; v < k; v++) net.addEdge(node(i, v), node(j, v), w);
    return fixed + net.maxFlow(s, t);
}
