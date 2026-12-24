#pragma once
#include <bits/stdc++.h>
using namespace std;

// a^e modulo mod, for e >= 0 and mod < 2^31.
long long power(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    for (a %= mod; e > 0; e >>= 1, a = a * a % mod)
        if (e & 1) r = r * a % mod;
    return r;
}
// The number that plays the role of 1 / a. mod must be prime and must not divide a.
long long inverse(long long a, long long mod) { return power(a, mod - 2, mod); }
