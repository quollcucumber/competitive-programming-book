#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "discrete-log-roots/primitive_root.hpp"

// Some r with r^2 = a (mod p), or -1 if there is none. p prime, 0 <= a < p.
long long sqrtCipolla(long long a, long long p) {
    if (a == 0 || p == 2) return a;
    if (powMod(a, (p - 1) / 2, p) != 1) return -1;
    long long t = 0, w;                       // w = t^2 - a must not be a square
    do {
        t++;
        w = ((__int128)t * t - a) % p;
        if (w < 0) w += p;
        if (w == 0) return t;                 // lucky: t is itself a root
    } while (powMod(w, (p - 1) / 2, p) == 1);
    using Num = pair<long long, long long>;   // (x, y) means x + y*omega, omega^2 = w
    auto mul = [&](Num u, Num v) -> Num {
        auto m = [&](long long x, long long y) { return (long long)((__int128)x * y % p); };
        return {(m(u.first, v.first) + m(m(u.second, v.second), w)) % p,
                (m(u.first, v.second) + m(u.second, v.first)) % p};
    };
    Num r = {1, 0}, b = {t, 1};
    for (long long e = (p + 1) / 2; e; e >>= 1, b = mul(b, b))
        if (e & 1) r = mul(r, b);
    return r.first;                           // the omega part is 0 here
}
