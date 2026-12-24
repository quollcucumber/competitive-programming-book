#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "discrete-log-roots/primitive_root.hpp"

// Some r with r^2 = a (mod p), or -1 if there is none. p prime, 0 <= a < p.
long long sqrtTonelli(long long a, long long p) {
    if (a == 0 || p == 2) return a;
    if (powMod(a, (p - 1) / 2, p) != 1) return -1;
    int s = __builtin_ctzll(p - 1);
    long long q = (p - 1) >> s;               // p - 1 = 2^s * q with q odd
    long long z = 2;
    while (powMod(z, (p - 1) / 2, p) == 1) z++;
    long long c = powMod(z, q, p);            // order of c is 2^m
    long long r = powMod(a, (q + 1) / 2, p);  // always: r^2 = a * t
    long long t = powMod(a, q, p);            // order of t is 2^i with i < m
    int m = s;
    while (t != 1) {
        int i = 0;
        for (long long u = t; u != 1; i++) u = (__int128)u * u % p;
        long long b = c;
        for (int j = 0; j < m - i - 1; j++) b = (__int128)b * b % p;
        c = (__int128)b * b % p;              // order 2^i
        r = (__int128)r * b % p;
        t = (__int128)t * c % p;              // order drops below 2^i
        m = i;
    }
    return r;
}
