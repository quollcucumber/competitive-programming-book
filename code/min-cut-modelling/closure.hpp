#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

// profit[i] may be negative. A pair (a, b) in needs means: if a is chosen, so is b.
// Returns the largest total profit (at least 0) and which items to choose.
pair<long long, vector<char>> bestClosure(const vector<long long>& profit,
                                          const vector<pair<int, int>>& needs) {
    int n = profit.size(), s = n, t = n + 1;
    Dinic net(n + 2);
    long long positive = 0;
    for (long long p : profit) positive += max(p, 0LL);
    const long long INF = positive + 1;       // dearer than giving up every gain
    for (int i = 0; i < n; i++) {
        if (profit[i] > 0) net.addEdge(s, i, profit[i]);
        if (profit[i] < 0) net.addEdge(i, t, -profit[i]);
    }
    for (auto [a, b] : needs) net.addEdge(a, b, INF);
    long long best = positive - net.maxFlow(s, t);
    vector<char> chosen(n);
    for (int i = 0; i < n; i++) chosen[i] = net.onSourceSide(i);
    return {best, chosen};
}
