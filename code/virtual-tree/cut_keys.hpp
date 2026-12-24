#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "virtual-tree/stack_build.hpp"

// Cheapest set of edges to delete so that no key can reach the root of the whole tree.
struct KeyCutter {
    const DfsLca& t;
    const vector<long long>& cheapest;  // cheapest edge from v to the root; root: infinity
    vector<long long> below;            // scratch space, all zero between queries
    vector<char> isKey;
    KeyCutter(const DfsLca& lca, const vector<long long>& c)
        : t(lca), cheapest(c), below(c.size(), 0), isKey(c.size(), 0) {}
    long long solve(const vector<int>& keys) {
        vector<pair<int, int>> edges;
        int top = buildWithStack(t, keys, edges);
        for (int v : keys) isKey[v] = 1;
        auto cost = [&](int v) {  // separate every key in v's subtree from the root
            return isKey[v] ? cheapest[v] : min(cheapest[v], below[v]);
        };
        for (auto [p, c] : edges) below[p] += cost(c);
        long long answer = cost(top);
        for (auto [p, c] : edges) below[p] = 0;  // clean up only what was touched
        for (int v : keys) isKey[v] = 0;
        return answer;
    }
};
