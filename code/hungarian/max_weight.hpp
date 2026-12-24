#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "hungarian/hungarian.hpp"

// Largest total weight of a matching in which vertices may stay single.
// w[i][j] is the weight of pairing row i with column j; use 0 if it is not allowed.
// partner[i] = column of row i, or -1.
pair<long long, vector<int>> maxWeightMatching(const vector<vector<long long>>& w) {
    int n = w.size(), m = n ? w[0].size() : 0;
    vector<vector<long long>> cost(n, vector<long long>(max(n, m), 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cost[i][j] = -max(w[i][j], 0LL);
    Assignment a = assignMin(cost);
    vector<int> partner = a.colOf;
    for (int i = 0; i < n; i++) if (cost[i][partner[i]] == 0) partner[i] = -1;
    return {-a.cost, partner};
}
