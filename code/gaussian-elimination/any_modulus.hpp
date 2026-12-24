#pragma once
#include <bits/stdc++.h>
using namespace std;

// Determinant modulo any m >= 1, prime or not. Entries in [0, m), m below 2^31.
long long determinantAnyMod(vector<vector<long long>> A, long long m) {
    int n = A.size();
    long long det = 1 % m;
    for (int c = 0; c < n; c++) {
        for (int i = c + 1; i < n; i++) {
            // Euclid's algorithm on the two leading entries, applied to whole rows
            while (A[i][c] != 0) {
                long long q = A[c][c] / A[i][c];
                for (int j = c; j < n; j++) A[c][j] = (A[c][j] + (m - q % m) * A[i][j]) % m;
                swap(A[c], A[i]);
                det = (m - det) % m;
            }
        }
        det = det * A[c][c] % m;
    }
    return det;
}
