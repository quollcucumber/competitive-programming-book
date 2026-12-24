#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mobius-inversion/mobius_sieve.hpp"

struct CoprimeGrid {
    vector<long long> M;                      // M[k] = mu(1) + ... + mu(k)
    explicit CoprimeGrid(int maxN) : M(maxN + 1, 0) {
        auto mu = mobiusSieve(maxN);
        for (int k = 1; k <= maxN; k++) M[k] = M[k - 1] + mu[k];
    }
    // Pairs 1 <= x <= a, 1 <= y <= b with gcd(x, y) = 1. Needs min(a, b) <= maxN.
    long long coprime(long long a, long long b) const {
        long long res = 0, top = min(a, b);
        for (long long l = 1, r; l <= top; l = r + 1) {
            r = min(a / (a / l), b / (b / l));     // last d with the same quotients
            res += (M[r] - M[l - 1]) * (a / l) * (b / l);
        }
        return res;
    }
    // Pairs in the same grid with gcd(x, y) = g, g >= 1.
    long long withGcd(long long a, long long b, long long g) const {
        return coprime(a / g, b / g);
    }
};
