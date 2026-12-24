#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/log_exp.hpp"

struct Factorials {
    vector<ll> fact, inv;
    Factorials(int n) : fact(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv[n] = power(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    }
};

// Connected labelled simple graphs on 0..n vertices (index 0 holds 0).
vector<ll> connectedGraphs(int n) {
    Factorials F(n);
    Poly g(n + 1);
    for (ll i = 0; i <= n; i++) g[i] = power(2, i * (i - 1) / 2) * F.inv[i] % MOD;
    Poly c = logarithm(g, n + 1);
    for (int i = 0; i <= n; i++) c[i] = c[i] * F.fact[i] % MOD;
    return c;
}

// Bell numbers 0..n: ways to split a set of i labelled things into nonempty blocks.
vector<ll> bellNumbers(int n) {
    Factorials F(n);
    Poly block(F.inv.begin(), F.inv.end());
    block[0] = 0;                                // e^x - 1
    Poly b = exponential(block, n + 1);
    for (int i = 0; i <= n; i++) b[i] = b[i] * F.fact[i] % MOD;
    return b;
}
