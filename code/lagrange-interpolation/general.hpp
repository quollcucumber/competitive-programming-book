#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll MOD = 1000000007;                   // any prime

ll power(ll base, ll exponent) {
    ll result = 1;
    for (base %= MOD; exponent > 0; exponent /= 2) {
        if (exponent & 1) result = result * base % MOD;
        base = base * base % MOD;
    }
    return result;
}

// The value at x of the polynomial of degree < n through (xs[i], ys[i]), 0 <= i < n.
// The xs must be distinct modulo MOD, everything in [0, MOD). O(n^2).
ll evaluateThrough(const vector<ll>& xs, const vector<ll>& ys, ll x) {
    int n = xs.size();
    ll result = 0;
    for (int i = 0; i < n; i++) {
        ll top = ys[i], bottom = 1;
        for (int j = 0; j < n; j++) {
            if (j == i) continue;
            top = top * (x - xs[j] + MOD) % MOD;
            bottom = bottom * (xs[i] - xs[j] + MOD) % MOD;
        }
        result = (result + top * power(bottom, MOD - 2)) % MOD;
    }
    return result;
}
