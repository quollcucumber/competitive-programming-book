#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;  // must be prime
using Row = vector<long long>;
using Matrix = vector<Row>;       // entries in [0, MOD)

long long power(long long base, long long exp) {
    long long result = 1;
    for (base %= MOD; exp > 0; exp /= 2, base = base * base % MOD)
        if (exp % 2) result = result * base % MOD;
    return result;
}

// Turns M into reduced row echelon form, looking for pivots in the first `cols` columns.
// Returns the pivot columns; pivot number r sits in row r. Their count is the rank.
vector<int> reduceRows(Matrix& M, int cols) {
    vector<int> pivots;
    int rows = M.size();
    for (int c = 0; c < cols && (int)pivots.size() < rows; c++) {
        int r = pivots.size(), p = r;
        while (p < rows && M[p][c] == 0) p++;
        if (p == rows) continue;  // nothing to divide by: c is a free column
        swap(M[p], M[r]);
        long long inv = power(M[r][c], MOD - 2);
        for (auto& x : M[r]) x = x * inv % MOD;
        for (int i = 0; i < rows; i++) {
            long long f = M[i][c];
            if (i == r || f == 0) continue;
            for (size_t j = c; j < M[i].size(); j++)
                M[i][j] = (M[i][j] + (MOD - f) * M[r][j]) % MOD;
        }
        pivots.push_back(c);
    }
    return pivots;
}

struct Solution {
    bool exists = false;
    Row x;          // one solution
    Matrix kernel;  // all solutions: x plus any combination of these vectors
};

// Solves A x = b for x with n entries.
Solution solveMod(Matrix A, const Row& b, int n) {
    for (size_t i = 0; i < A.size(); i++) A[i].push_back(b[i]);
    vector<int> pivots = reduceRows(A, n);
    Solution s;
    for (size_t i = pivots.size(); i < A.size(); i++)
        if (A[i][n] != 0) return s;  // this row says 0 = something non-zero
    s.exists = true;
    s.x.assign(n, 0);
    vector<bool> isPivot(n, false);
    for (size_t r = 0; r < pivots.size(); r++)
        s.x[pivots[r]] = A[r][n], isPivot[pivots[r]] = true;
    for (int c = 0; c < n; c++) {
        if (isPivot[c]) continue;
        Row v(n, 0);
        v[c] = 1;  // this free variable is 1, the other free ones are 0
        for (size_t r = 0; r < pivots.size(); r++) v[pivots[r]] = (MOD - A[r][c]) % MOD;
        s.kernel.push_back(v);
    }
    return s;
}
