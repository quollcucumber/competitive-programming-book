#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lagrange-interpolation/general.hpp"

// Coefficients (low first) of the polynomial of degree < n through the points. O(n^2).
vector<ll> coefficientsThrough(const vector<ll>& xs, const vector<ll>& ys) {
    int n = xs.size();
    vector<ll> all(n + 1), result(n);            // all = product of (x - xs[j])
    all[0] = 1;
    for (int j = 0; j < n; j++)                  // multiply by (x - xs[j])
        for (int d = j + 1; d >= 0; d--)
            all[d] = ((d ? all[d - 1] : 0) + (MOD - xs[j]) * all[d]) % MOD;
    vector<ll> q(n);
    for (int i = 0; i < n; i++) {
        ll carry = 0, bottom = 0;                // q = all / (x - xs[i]), from the top
        for (int d = n - 1; d >= 0; d--) {
            carry = (all[d + 1] + xs[i] * carry) % MOD;
            q[d] = carry;
            bottom = (bottom * xs[i] + q[d]) % MOD;   // Horner: q(xs[i])
        }
        ll scale = ys[i] * power(bottom, MOD - 2) % MOD;
        for (int d = 0; d < n; d++) result[d] = (result[d] + scale * q[d]) % MOD;
    }
    return result;
}
