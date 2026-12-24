#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lagrange-interpolation/general.hpp"

// ys[i] = f(i) for i = 0, 1, ..., d, where f has degree at most d < MOD. Returns f(x).
// 0 <= x; x may be far larger than MOD. O(d + log MOD).
ll evaluateConsecutive(const vector<ll>& ys, ll x) {
    int d = (int)ys.size() - 1;
    x %= MOD;
    vector<ll> before(d + 2, 1), after(d + 2, 1), inv(d + 1, 1);
    for (int i = 0; i <= d; i++) before[i + 1] = before[i] * (x - i + MOD) % MOD;
    for (int i = d; i >= 0; i--) after[i] = after[i + 1] * (x - i + MOD) % MOD;
    ll factorial = 1;
    for (int i = 2; i <= d; i++) factorial = factorial * i % MOD;
    inv[d] = power(factorial, MOD - 2);          // inv[i] = 1 / i!
    for (int i = d; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    ll result = 0;
    for (int i = 0; i <= d; i++) {
        ll term = ys[i] * before[i] % MOD * after[i + 1] % MOD;
        term = term * inv[i] % MOD * inv[d - i] % MOD;
        result += (d - i) % 2 ? MOD - term : term;
    }
    return result % MOD;
}
