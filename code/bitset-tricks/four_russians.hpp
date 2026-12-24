#pragma once
#include <bits/stdc++.h>
using namespace std;

// Product of two n x n matrices over {0, 1} with "or" as addition, n <= N:
// c[i][j] = 1 if a[i][k] = b[k][j] = 1 for some k.
template <size_t N>
vector<bitset<N>> booleanProduct(const vector<bitset<N>>& a, const vector<bitset<N>>& b) {
    const int T = 8;  // rows of b per block
    int n = a.size();
    vector<bitset<N>> c(n), table(1 << T);
    for (int from = 0; from < n; from += T) {
        int size = min(T, n - from);
        // table[S]: the "or" of the rows from + t of b, for all t in S
        for (int S = 1; S < 1 << size; S++)
            table[S] = table[S & (S - 1)] | b[from + __builtin_ctz(S)];
        for (int i = 0; i < n; i++) {
            int S = 0;
            for (int t = 0; t < size; t++) S |= a[i][from + t] << t;
            c[i] |= table[S];
        }
    }
    return c;
}
