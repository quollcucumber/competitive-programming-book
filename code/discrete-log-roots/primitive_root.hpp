#pragma once
#include <bits/stdc++.h>
using namespace std;

long long powMod(long long a, long long e, long long m) {
    long long r = 1 % m;
    for (a %= m; e; e >>= 1, a = (__int128)a * a % m)
        if (e & 1) r = (__int128)r * a % m;
    return r;
}

// The different primes dividing n >= 1, by trial division.
vector<long long> primeDivisors(long long n) {
    vector<long long> ps;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) {
            ps.push_back(p);
            while (n % p == 0) n /= p;
        }
    if (n > 1) ps.push_back(n);
    return ps;
}

// Smallest e >= 1 with a^e = 1 (mod m). Needs gcd(a, m) = 1 and phi = phi(m).
long long orderOf(long long a, long long m, long long phi) {
    long long e = phi;
    for (long long q : primeDivisors(phi))
        while (e % q == 0 && powMod(a, e / q, m) == 1 % m) e /= q;
    return e;
}

// Smallest primitive root of a prime p.
long long primitiveRoot(long long p) {
    if (p == 2) return 1;
    auto qs = primeDivisors(p - 1);
    for (long long g = 2;; g++) {
        bool ok = true;
        for (long long q : qs) ok = ok && powMod(g, (p - 1) / q, p) != 1;
        if (ok) return g;
    }
}
