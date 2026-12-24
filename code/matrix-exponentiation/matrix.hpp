#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
using Matrix = vector<vector<long long>>;  // entries in [0, MOD)

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size(), inner = B.size(), m = B[0].size();
    Matrix C(n, vector<long long>(m, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < inner; k++) {
            if (A[i][k] == 0) continue;
            for (int j = 0; j < m; j++) C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
        }
    return C;
}

Matrix matrixPower(Matrix A, long long exp) {  // A is square, exp >= 0
    int n = A.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1;
    for (; exp > 0; exp /= 2) {
        if (exp % 2) result = multiply(result, A);
        if (exp > 1) A = multiply(A, A);
    }
    return result;
}
