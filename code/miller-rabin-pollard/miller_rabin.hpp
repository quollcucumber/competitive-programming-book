#pragma once
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

// Both need m >= 1. mulMod needs a, b < 2^64; the product is at most 128 bits.
ull mulMod(ull a, ull b, ull m) { return (unsigned __int128)a * b % m; }
ull powMod(ull a, ull e, ull m) {
    ull r = 1 % m;
    for (a %= m; e; e >>= 1, a = mulMod(a, a, m))
        if (e & 1) r = mulMod(r, a, m);
    return r;
}

// Exact for every n < 2^64: these twelve bases have been checked to leave no liar.
bool isPrime(ull n) {
    const ull bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (ull p : bases)
        if (n % p == 0) return n == p;        // also removes every even n
    int s = __builtin_ctzll(n - 1);           // n - 1 = 2^s * d with d odd
    ull d = (n - 1) >> s;
    for (ull a : bases) {
        ull x = powMod(a, d, n);
        if (x == 1 || x == n - 1) continue;   // a says "maybe prime"
        bool witness = true;
        for (int i = 1; i < s && witness; i++) {
            x = mulMod(x, x, n);
            if (x == n - 1) witness = false;  // reached -1, so a says "maybe prime"
        }
        if (witness) return false;
    }
    return true;
}
