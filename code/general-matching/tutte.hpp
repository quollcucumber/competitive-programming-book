#pragma once
#include <bits/stdc++.h>
using namespace std;

// Size of a maximum matching, computed as rank / 2 of a random Tutte matrix mod p.
// Never too large. Too small with probability below n / p.
int matchingSizeByRank(int n, const vector<pair<int, int>>& edges, mt19937_64& rng) {
    const long long P = 1'000'000'007;
    vector<vector<long long>> a(n, vector<long long>(n, 0));
    for (auto [u, v] : edges) if (u != v) {
        long long x = rng() % (P - 1) + 1;
        a[u][v] = x;
        a[v][u] = P - x;
    }
    int rank = 0;
    for (int col = 0; col < n; col++) {
        int pivot = rank;
        while (pivot < n && a[pivot][col] == 0) pivot++;
        if (pivot == n) continue;
        swap(a[pivot], a[rank]);
        long long inv = 1, b = a[rank][col];
        for (long long e = P - 2; e; e >>= 1, b = b * b % P) if (e & 1) inv = inv * b % P;
        for (int i = rank + 1; i < n; i++) if (a[i][col]) {
            long long f = a[i][col] * inv % P;
            for (int j = col; j < n; j++) a[i][j] = (a[i][j] + (P - f) * a[rank][j]) % P;
        }
        rank++;
    }
    return rank / 2;
}
