#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"
using Poly = vector<ll>;                         // coefficients in [0, MOD), low first

// First n coefficients of 1 / a. Needs a[0] != 0 and n >= 1.
Poly inverse(const Poly& a, int n) {
    Poly g = {power(a[0], MOD - 2)};
    for (int have = 1; have < n; have *= 2) {    // g is correct modulo x^have
        int size = 4 * have;
        Poly p(a.begin(), a.begin() + min<int>(a.size(), 2 * have));
        p.resize(size);
        g.resize(size);
        ntt(p);
        ntt(g);
        for (int i = 0; i < size; i++) g[i] = g[i] * (2 + MOD - p[i] * g[i] % MOD) % MOD;
        ntt(g, true);
        g.resize(2 * have);
    }
    g.resize(n);
    return g;
}
