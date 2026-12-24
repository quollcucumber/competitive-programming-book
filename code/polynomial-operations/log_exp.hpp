#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/inverse.hpp"

Poly derivative(const Poly& a) {
    Poly d;
    for (size_t i = 1; i < a.size(); i++) d.push_back(a[i] * i % MOD);
    return d;
}
Poly integral(const Poly& a) {                   // constant term 0
    int n = a.size();
    vector<ll> inv(n + 1, 1);                    // inv[i] = 1 / i
    for (int i = 2; i <= n; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    Poly s(n + 1);
    for (int i = 0; i < n; i++) s[i + 1] = a[i] * inv[i + 1] % MOD;
    return s;
}

// First n coefficients of ln a. Needs a[0] = 1 and n >= 1.
Poly logarithm(const Poly& a, int n) {
    Poly r = multiply(derivative(a), inverse(a, n));
    r.resize(n - 1);
    return integral(r);
}

// First n coefficients of e^a. Needs a[0] = 0 and n >= 1.
Poly exponential(const Poly& a, int n) {
    Poly g = {1};
    for (int have = 1; have < n; have *= 2) {    // g is correct modulo x^have
        Poly h = logarithm(g, 2 * have);
        for (int i = 0; i < 2 * have; i++) {     // h = 1 + a - ln g
            ll target = i < (int)a.size() ? a[i] : 0;
            h[i] = (target - h[i] + MOD) % MOD;
        }
        h[0] = (h[0] + 1) % MOD;
        g = multiply(g, h);
        g.resize(2 * have);
    }
    g.resize(n);
    return g;
}
