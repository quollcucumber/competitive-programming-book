#pragma once
#include <bits/stdc++.h>
using namespace std;

// Matrix i (0-based) has d[i] rows and d[i+1] columns. Finds the cheapest order.
struct MatrixChain {
    vector<vector<long long>> cost;  // cost[l][r]: product of matrices l, ..., r-1
    vector<vector<int>> cut;         // the best last cut for l, ..., r-1

    MatrixChain(const vector<int>& d) {
        int n = d.size() - 1;
        cost.assign(n + 1, vector<long long>(n + 1, 0));
        cut.assign(n + 1, vector<int>(n + 1, 0));
        for (int l = n - 1; l >= 0; l--)     // both shorter pieces are ready:
            for (int r = l + 2; r <= n; r++) {  // [l, m) is in this row, [m, r) below
                cost[l][r] = LLONG_MAX;
                for (int m = l + 1; m < r; m++) {
                    long long c = cost[l][m] + cost[m][r] + (long long)d[l] * d[m] * d[r];
                    if (c < cost[l][r]) cost[l][r] = c, cut[l][r] = m;
                }
            }
    }
    string brackets(int l, int r) {  // e.g. "((0 1) 2)"
        if (r == l + 1) return to_string(l);
        return "(" + brackets(l, cut[l][r]) + " " + brackets(cut[l][r], r) + ")";
    }
};
