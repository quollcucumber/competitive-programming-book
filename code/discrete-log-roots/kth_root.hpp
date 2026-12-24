#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "discrete-log-roots/primitive_root.hpp"
#include "discrete-log-roots/bsgs.hpp"

// All x in [0, p) with x^k = a (mod p), sorted. p prime, k >= 1, 0 <= a < p.
vector<long long> kthRoots(long long k, long long a, long long p) {
    if (a == 0) return {0};
    long long n = p - 1, g = primitiveRoot(p);
    long long s = bsgs(g, a, p);              // a = g^s
    long long d = __gcd(k, n);
    if (s % d) return {};
    // Solve k*y = s (mod n): divide by d, then y = (s/d) * (k/d)^(-1) (mod n/d).
    long long M = n / d, r0 = M, r1 = k / d % M, u0 = 0, u1 = 1;
    while (r1) {                              // extended Euclid: r = u * (k/d) (mod M)
        long long q = r0 / r1;
        r0 -= q * r1; swap(r0, r1);
        u0 -= q * u1; swap(u0, u1);
    }
    long long inv = (u0 % M + M) % M;
    long long y = (__int128)(s / d) * inv % M;
    long long x = powMod(g, y, p), jump = powMod(g, M, p);
    vector<long long> res;
    for (long long i = 0; i < d; i++) {       // y, y + M, y + 2M, ...
        res.push_back(x);
        x = (__int128)x * jump % p;
    }
    sort(res.begin(), res.end());
    return res;
}
