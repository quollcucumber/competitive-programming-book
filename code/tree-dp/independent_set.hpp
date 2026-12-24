#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest total value of a set of vertices with no two joined by an edge.
// value[v] may be negative; the empty set (total 0) is allowed.
struct IndependentSet {
    const vector<vector<int>>& adj;
    const vector<long long>& value;
    // Best totals inside the subtree of v: {v not taken, v taken}.
    pair<long long, long long> solve(int v, int parent) {
        long long skip = 0, take = value[v];
        for (int c : adj[v]) if (c != parent) {
            auto [childSkip, childTake] = solve(c, v);
            skip += max(childSkip, childTake);
            take += childSkip;
        }
        return {skip, take};
    }
};

long long maxIndependentSet(const vector<vector<int>>& adj,
                            const vector<long long>& value) {
    auto [skip, take] = IndependentSet{adj, value}.solve(0, -1);
    return max(skip, take);
}
