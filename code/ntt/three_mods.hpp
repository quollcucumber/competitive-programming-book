#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"

// a * b modulo any m up to 2^31. Entries in [0, m).
// Needs min(length) * (m - 1)^2 < 7.8e25 and total length at most 2^23.
vector<ll> multiplyAnyMod(const vector<ll>& a, const vector<ll>& b, ll m) {
    constexpr int M1 = 998244353, M2 = 167772161, M3 = 469762049;   // all have root 3
    auto product = [&](auto prime) {
        constexpr int M = decltype(prime)::value;
        vector<ll> x = a, y = b;
        for (ll& v : x) v %= M;
        for (ll& v : y) v %= M;
        return multiply<M>(x, y);
    };
    vector<ll> r1 = product(integral_constant<int, M1>());
    vector<ll> r2 = product(integral_constant<int, M2>());
    vector<ll> r3 = product(integral_constant<int, M3>());
    const ll inv1 = power(M1, M2 - 2, M2);                       // 1 / M1 mod M2
    const ll inv12 = power((ll)M1 * M2 % M3, M3 - 2, M3);        // 1 / (M1 M2) mod M3
    vector<ll> c(r1.size());
    for (size_t i = 0; i < c.size(); i++) {
        // true value = r1 + M1 * s + M1 * M2 * t with 0 <= s < M2, 0 <= t < M3
        ll s = ((r2[i] - r1[i]) % M2 + M2) * inv1 % M2;
        ll known = r1[i] + M1 * s;                               // below M1 * M2 < 2^58
        ll t = ((r3[i] - known) % M3 + M3) * inv12 % M3;
        c[i] = (known + (ll)M1 * M2 % m * t) % m;
    }
    return c;
}
