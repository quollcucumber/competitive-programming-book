#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/log_exp.hpp"

// First n coefficients of the square root whose constant term is 1. Needs a[0] = 1.
Poly squareRoot(const Poly& a, int n) {
    const ll half = (MOD + 1) / 2;
    Poly g = {1};
    for (int have = 1; have < n; have *= 2) {
        Poly cut(a.begin(), a.begin() + min<int>(a.size(), 2 * have));
        Poly q = multiply(cut, inverse(g, 2 * have));
        q.resize(2 * have);
        g.resize(2 * have);
        for (int i = 0; i < 2 * have; i++) g[i] = (g[i] + q[i]) * half % MOD;
    }
    g.resize(n);
    return g;
}

// First n coefficients of a^k, for any a and any integer k >= 0. n >= 1.
Poly powerSeries(const Poly& a, ll k, int n) {
    Poly result(n);
    if (k == 0) { result[0] = 1; return result; }
    int z = 0;                                   // a = x^z * lead * (1 + ...)
    while (z < (int)a.size() && a[z] == 0) z++;
    if (z == (int)a.size() || (z > 0 && k > (n - 1) / z)) return result;   // all zero
    int rest = n - z * k;                        // the answer starts with z*k zeros
    ll lead = a[z], invLead = power(lead, MOD - 2);
    Poly b(a.begin() + z, a.end());
    for (ll& x : b) x = x * invLead % MOD;       // now b[0] = 1
    b = logarithm(b, rest);
    for (ll& x : b) x = x * (k % MOD) % MOD;
    b = exponential(b, rest);
    ll scale = power(lead, k);
    for (int i = 0; i < rest; i++) result[z * k + i] = b[i] * scale % MOD;
    return result;
}
