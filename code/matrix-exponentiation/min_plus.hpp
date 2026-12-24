#pragma once
#include <bits/stdc++.h>
using namespace std;

using Dist = vector<vector<long long>>;
const long long INF = 4e18;  // "no walk"; real totals must stay below 2e18 in size

Dist minPlus(const Dist& A, const Dist& B) {
    int n = A.size();
    Dist C(n, vector<long long>(n, INF));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) {
            if (A[i][k] == INF) continue;
            for (int j = 0; j < n; j++)
                if (B[k][j] != INF) C[i][j] = min(C[i][j], A[i][k] + B[k][j]);
        }
    return C;
}

// W[i][j] = cheapest single edge i -> j, or INF. Cheapest walks with exactly k edges.
Dist exactlyKEdges(Dist W, long long k) {
    int n = W.size();
    Dist result(n, vector<long long>(n, INF));
    for (int i = 0; i < n; i++) result[i][i] = 0;  // the identity for min-plus
    for (; k > 0; k /= 2) {
        if (k % 2) result = minPlus(result, W);
        if (k > 1) W = minPlus(W, W);
    }
    return result;
}
