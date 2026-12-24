#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"

// Both factors unknown. Calls leaf(i, h) for i = 0, 1, 2, ..., where
// h = sum over j + k = i - 1 of f[j] * g[k]; leaf must then fill in f[i] and g[i].
// Sizes of f and g must be the same power of two.
template <class Leaf>
void solveRelaxed(vector<ll>& f, vector<ll>& g, Leaf leaf) {
    vector<ll> h(f.size());
    auto part = [](const vector<ll>& v, int l, int r) {
        return vector<ll>(v.begin() + l, v.begin() + r);
    };
    auto solve = [&](auto&& self, int l, int r) -> void {
        if (r - l == 1) { leaf(l, h[l]); return; }
        int m = (l + r) / 2;
        self(self, l, m);
        auto add = [&](const vector<ll>& p, int offset) {
            for (int i = 0; i < (int)p.size(); i++) {
                int target = i + offset + 1;
                if (m <= target && target < r) h[target] = (h[target] + p[i]) % MOD;
            }
        };
        if (l == 0) {
            add(multiply(part(f, 0, m), part(g, 0, m)), 0);
        } else {                                 // here r - l <= l, so [0, r-l) is known
            add(multiply(part(f, l, m), part(g, 0, r - l)), l);
            add(multiply(part(g, l, m), part(f, 0, r - l)), l);
        }
        self(self, m, r);
    };
    solve(solve, 0, f.size());
}
