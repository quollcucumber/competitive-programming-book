#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gaussian-elimination/determinant.hpp"

// next[v] lists the heads of the arcs leaving v; every arc goes to a larger number.
// Returns the sum over families of vertex-disjoint paths, path i from source[i] to
// target[s[i]], of the sign of the permutation s.
long long disjointPaths(const vector<vector<int>>& next,
                        const vector<int>& source, const vector<int>& target) {
    int n = next.size(), k = source.size();
    Matrix paths(k, Row(k));
    for (int i = 0; i < k; i++) {
        vector<long long> ways(n, 0);
        ways[source[i]] = 1;
        for (int v = 0; v < n; v++)
            for (int to : next[v]) ways[to] = (ways[to] + ways[v]) % MOD;
        for (int j = 0; j < k; j++) paths[i][j] = ways[target[j]];
    }
    return determinant(paths);
}
