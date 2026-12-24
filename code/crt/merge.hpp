#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gcd-euclid/ext_gcd.hpp"

struct Congruence {
    long long r, m;  // x == r (mod m) with 0 <= r < m; m == 0 means "no solution"
};

// Both moduli >= 1 and both remainders reduced. lcm(m1, m2) must be below 9e18.
Congruence mergeTwo(Congruence p, Congruence q) {
    if (p.m == 0 || q.m == 0) return {0, 0};
    Bezout s = extGcd(p.m, q.m);                  // p.m * s.x == s.g (mod q.m)
    long long diff = q.r - p.r;
    if (diff % s.g != 0) return {0, 0};
    long long step = q.m / s.g;
    long long k = (long long)((__int128)(diff / s.g) * s.x % step);
    if (k < 0) k += step;
    return {p.r + p.m * k, p.m * step};           // 0 <= k < step, so this is reduced
}

Congruence mergeAll(const vector<Congruence>& system) {
    Congruence all = {0, 1};                      // satisfied by every integer
    for (Congruence c : system) all = mergeTwo(all, c);
    return all;
}
