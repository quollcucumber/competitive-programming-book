#pragma once
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;
const ull MOD = (1ULL << 61) - 1;   // a prime

ull addMod(ull a, ull b) { a += b; return a >= MOD ? a - MOD : a; }
ull subMod(ull a, ull b) { return a >= b ? a - b : a + MOD - b; }
ull mulMod(ull a, ull b) {          // needs a, b < MOD
    __uint128_t x = (__uint128_t)a * b;
    ull high = (ull)(x >> 61), low = (ull)x & MOD;
    return addMod(high, low);       // because 2^61 = 1 modulo MOD
}

ull randomBase() {
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    return rng() % (MOD - 1000) + 500;
}
