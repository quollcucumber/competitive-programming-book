#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "matrix-exponentiation/matrix.hpp"

// f(n) = c[0] f(n-1) + c[1] f(n-2) + ... + c[k-1] f(n-k) + constant for n >= k,
// with f(0..k-1) = first. All inputs in [0, MOD). Returns f(n) in O(k^3 log n).
long long recurrenceTerm(const vector<long long>& c, long long constant,
                         const vector<long long>& first, long long n) {
    int k = c.size();
    if (n < k) return first[n];
    // State, top to bottom: f(i), f(i-1), ..., f(i-k+1), 1.
    Matrix step(k + 1, vector<long long>(k + 1, 0));
    for (int j = 0; j < k; j++) step[0][j] = c[j];
    step[0][k] = constant;
    for (int r = 1; r < k; r++) step[r][r - 1] = 1;  // every value moves down one row
    step[k][k] = 1;
    Matrix state(k + 1, vector<long long>(1, 1));
    for (int r = 0; r < k; r++) state[r][0] = first[k - 1 - r];
    return multiply(matrixPower(step, n - (k - 1)), state)[0][0];
}
