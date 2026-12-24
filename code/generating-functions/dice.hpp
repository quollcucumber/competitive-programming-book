#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll MOD = 998244353;

ll power(ll base, ll exponent) {
    ll result = 1;
    for (base %= MOD; exponent > 0; exponent /= 2) {
        if (exponent & 1) result = result * base % MOD;
        base = base * base % MOD;
    }
    return result;
}

struct Binomials {
    vector<ll> fact, inv;
    Binomials(int n) : fact(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv[n] = power(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    }
    ll choose(int n, int k) const {
        return k < 0 || k > n ? 0 : fact[n] * inv[k] % MOD * inv[n - k] % MOD;
    }
};

// Number of (v_1, ..., v_k) with 0 <= v_i < m and sum n: coefficient of x^n in
// (1 - x^m)^k * (1 - x)^(-k). Needs k, m >= 1 and C built up to n + k.
ll boundedSums(int k, int m, int n, const Binomials& C) {
    ll total = 0;
    for (int j = 0; j <= k && (ll)j * m <= n; j++) {
        ll term = C.choose(k, j) * C.choose(n - j * m + k - 1, k - 1) % MOD;
        total += j % 2 ? MOD - term : term;
    }
    return total % MOD;
}
