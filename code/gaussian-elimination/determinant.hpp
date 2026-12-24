#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gaussian-elimination/mod_solve.hpp"

long long determinant(Matrix A) {  // square, modulo the prime MOD
    int n = A.size();
    long long det = 1;
    for (int c = 0; c < n; c++) {
        int p = c;
        while (p < n && A[p][c] == 0) p++;
        if (p == n) return 0;
        if (p != c) swap(A[p], A[c]), det = MOD - det;
        det = det * A[c][c] % MOD;
        long long inv = power(A[c][c], MOD - 2);
        for (int i = c + 1; i < n; i++) {
            long long f = A[i][c] * inv % MOD;
            if (f == 0) continue;
            for (int j = c; j < n; j++) A[i][j] = (A[i][j] + (MOD - f) * A[c][j]) % MOD;
        }
    }
    return det;
}

// Returns an empty matrix if A has no inverse.
Matrix inverseMatrix(Matrix A) {
    int n = A.size();
    for (int i = 0; i < n; i++) {
        A[i].resize(2 * n, 0);
        A[i][n + i] = 1;  // the identity is glued on the right
    }
    if ((int)reduceRows(A, n).size() < n) return {};
    for (auto& row : A) row.erase(row.begin(), row.begin() + n);
    return A;
}
