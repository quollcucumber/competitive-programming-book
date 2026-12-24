#pragma once
#include <bits/stdc++.h>
using namespace std;

// Solves A x = b for a square A with real entries.
// Returns an empty vector if A is singular, up to the tolerance eps.
vector<double> solveReal(vector<vector<double>> A, vector<double> b, double eps = 1e-9) {
    int n = A.size();
    for (int c = 0; c < n; c++) {
        int p = c;
        for (int i = c + 1; i < n; i++)
            if (fabs(A[i][c]) > fabs(A[p][c])) p = i;  // the largest candidate
        if (fabs(A[p][c]) < eps) return {};
        swap(A[p], A[c]);
        swap(b[p], b[c]);
        for (int i = c + 1; i < n; i++) {
            double f = A[i][c] / A[c][c];
            for (int j = c; j < n; j++) A[i][j] -= f * A[c][j];
            b[i] -= f * b[c];
        }
    }
    vector<double> x(n);
    for (int r = n - 1; r >= 0; r--) {  // back substitution, last variable first
        x[r] = b[r];
        for (int j = r + 1; j < n; j++) x[r] -= A[r][j] * x[j];
        x[r] /= A[r][r];
    }
    return x;
}
