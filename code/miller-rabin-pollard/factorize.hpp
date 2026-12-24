#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "miller-rabin-pollard/rho_brent.hpp"

void splitInto(ull n, vector<ull>& out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    ull d = rhoBrent(n);
    splitInto(d, out);
    splitInto(n / d, out);
}

// Prime factors of n >= 1 in increasing order, repeated as often as they divide n.
vector<ull> factorize(ull n) {
    vector<ull> f;
    for (ull p = 2; p < 50; p++)              // small primes first, they are common
        while (n % p == 0) { f.push_back(p); n /= p; }
    splitInto(n, f);
    sort(f.begin(), f.end());
    return f;
}
