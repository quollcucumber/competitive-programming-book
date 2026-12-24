#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"

// Solves f[i] = c[i] + sum over j = 1..i of g[j] * f[i - j], for 0 <= i < c.size().
// g is fully known and at least as long as c; g[0] is ignored.
vector<ll> solveOnline(const vector<ll>& c, const vector<ll>& g) {
    vector<ll> f = c;
    auto solve = [&](auto&& self, int l, int r) -> void {        // half-open [l, r)
        if (r - l <= 1) return;                  // f[l] has received everything
        int m = (l + r) / 2;
        self(self, l, m);
        vector<ll> left(f.begin() + l, f.begin() + m);
        vector<ll> shifts(g.begin(), g.begin() + (r - l));
        vector<ll> add = multiply(left, shifts);
        for (int i = m; i < r; i++) f[i] = (f[i] + add[i - l]) % MOD;
        self(self, m, r);
    };
    solve(solve, 0, c.size());
    return f;
}
