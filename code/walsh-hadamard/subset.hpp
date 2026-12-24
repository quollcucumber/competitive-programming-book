#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "walsh-hadamard/transforms.hpp"

// c[S] = sum of a[T] * b[S \ T] over all T inside S. Sizes 2^m, entries in [0, MOD).
vector<ll> subsetConvolve(const vector<ll>& a, const vector<ll>& b) {
    int size = a.size(), m = __builtin_ctz(size), w = m + 1;
    auto ranked = [&](const vector<ll>& f) {     // t[S * w + r]: sum of f[T], |T| = r
        vector<int> t(size * w);
        for (int S = 0; S < size; S++) t[S * w + __builtin_popcount(S)] = f[S];
        for (int bit = 1; bit < size; bit *= 2)
            for (int S = 0; S < size; S++)
                if (S & bit)
                    for (int r = 0; r < w; r++) {
                        int& x = t[S * w + r];
                        x += t[(S ^ bit) * w + r];
                        if (x >= MOD) x -= MOD;
                    }
        return t;
    };
    vector<int> x = ranked(a), y = ranked(b);
    for (int S = 0; S < size; S++) {             // multiply the two rank polynomials of S
        int *p = &x[S * w], *q = &y[S * w];
        for (int r = m; r >= 0; r--) {           // high ranks first: p[0..r] still intact
            unsigned long long sum = 0;          // at most 21 terms below 2^60: reduce
            for (int i = 0; i <= r; i++) sum += (ll)p[i] * q[r - i] % MOD;
            p[r] = sum % MOD;
        }
    }
    for (int bit = 1; bit < size; bit *= 2)      // undo the submask sums
        for (int S = 0; S < size; S++)
            if (S & bit)
                for (int r = 0; r < w; r++) {
                    int& v = x[S * w + r];
                    v -= x[(S ^ bit) * w + r];
                    if (v < 0) v += MOD;
                }
    vector<ll> c(size);
    for (int S = 0; S < size; S++) c[S] = x[S * w + __builtin_popcount(S)];
    return c;
}
