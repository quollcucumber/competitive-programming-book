#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "matrix-exponentiation/matrix.hpp"

// Answers many questions "what is A^e times v?" about one fixed n by n matrix A.
struct MatrixPowers {
    vector<Matrix> square;  // square[b] = A^(2^b)

    // Exponents may use the lowest `bits` bits, bits >= 1. Costs O(n^3 * bits).
    MatrixPowers(const Matrix& A, int bits) : square{A} {
        while ((int)square.size() < bits)
            square.push_back(multiply(square.back(), square.back()));
    }
    // O(n^2 * bits), because only matrix times vector is needed.
    vector<long long> apply(long long exp, vector<long long> v) const {
        for (int b = 0; exp >> b; b++) {
            if (!(exp >> b & 1)) continue;
            vector<long long> next(v.size(), 0);
            for (size_t i = 0; i < v.size(); i++)
                for (size_t j = 0; j < v.size(); j++)
                    next[i] = (next[i] + square[b][i][j] * v[j]) % MOD;
            v = next;
        }
        return v;
    }
};
