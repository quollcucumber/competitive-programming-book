#pragma once
#include <bits/stdc++.h>
using namespace std;

// A chosen set must contain the parent of each chosen vertex (except the root's).
// Result f: f[k] = largest total value of such a set with exactly k vertices, k <= limit.
struct TreeKnapsack {
    const vector<vector<int>>& adj;
    const vector<long long>& value;
    int limit;  // the table never grows past this many vertices
    vector<long long> solve(int v, int parent) {
        vector<long long> f{0, value[v]};  // sets inside the part merged so far
        if (limit == 0) f.pop_back();
        for (int c : adj[v]) if (c != parent) {
            vector<long long> g = solve(c, v);
            int a = f.size() - 1, b = g.size() - 1;
            vector<long long> merged(min(a + b, limit) + 1, LLONG_MIN);
            merged[0] = 0;
            for (int i = 1; i <= a; i++)  // i >= 1: v itself must be in the set
                for (int j = 0; j <= b && i + j <= limit; j++)
                    merged[i + j] = max(merged[i + j], f[i] + g[j]);
            f = move(merged);
        }
        return f;
    }
};
