#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Assignment {
    long long cost;
    vector<int> colOf;                        // colOf[i] = column given to row i
    vector<long long> u, v;                   // prices: u[i] + v[j] <= cost[i][j]
};
// cost has n rows and m columns, 0 <= n <= m, any signs. Every row gets its own column.
Assignment assignMin(const vector<vector<long long>>& cost) {
    const long long INF = LLONG_MAX / 4;
    int n = cost.size(), m = n ? cost[0].size() : 0;
    vector<long long> u(n, 0), v(m + 1, 0);
    vector<int> rowOf(m + 1, -1), from(m + 1, -1);
    for (int r = 0; r < n; r++) {
        vector<long long> slack(m + 1, INF);  // smallest gap from a reached row to j
        vector<char> reached(m + 1, 0);
        int j = m;                            // column m is fake: it holds the new row
        rowOf[m] = r;
        while (rowOf[j] != -1) {
            reached[j] = 1;
            int i = rowOf[j], best = -1;
            for (int k = 0; k < m; k++) if (!reached[k]) {
                long long gap = cost[i][k] - u[i] - v[k];
                if (gap < slack[k]) { slack[k] = gap; from[k] = j; }
                if (best == -1 || slack[k] < slack[best]) best = k;
            }
            long long d = slack[best];
            for (int k = 0; k <= m; k++) {
                if (reached[k]) { u[rowOf[k]] += d; v[k] -= d; }
                else slack[k] -= d;
            }
            j = best;                         // its edge is now tight
        }
        for (; j != m; j = from[j]) rowOf[j] = rowOf[from[j]];   // augment
    }
    Assignment res{0, vector<int>(n), u, vector<long long>(v.begin(), v.end() - 1)};
    for (int j = 0; j < m; j++) if (rowOf[j] != -1) {
        res.colOf[rowOf[j]] = j;
        res.cost += cost[rowOf[j]][j];
    }
    return res;
}
