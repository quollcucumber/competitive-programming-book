#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "randomised-algorithms/shuffle.hpp"

using Matrix = vector<vector<long long>>;  // n x n, entries in 0..P-1
const long long P = (1LL << 61) - 1;       // a prime

vector<long long> applyTo(const Matrix& m, const vector<long long>& x) {
    int n = x.size();
    vector<long long> y(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) y[i] = (y[i] + (__int128)m[i][j] * x[j]) % P;
    return y;
}

// Is A * B = C modulo P? "No" is always right, a wrong "yes" has probability at most 1/P.
bool productIs(const Matrix& A, const Matrix& B, const Matrix& C) {
    vector<long long> r(A.size());
    for (auto& x : r) x = randomInt(0, P - 1);
    return applyTo(A, applyTo(B, r)) == applyTo(C, r);
}
