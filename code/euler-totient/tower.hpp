#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "modular-arithmetic/power.hpp"
#include "euler-totient/single_value.hpp"

const long long TOWER_CAP = 2e18;

long long cappedPow(long long a, long long e) {  // min(a^e, TOWER_CAP), a >= 1, e >= 0
    long long result = 1;
    if (a == 1) return 1;
    for (; e > 0; e--) {                         // at most 61 rounds, since a >= 2
        if (result > TOWER_CAP / a) return TOWER_CAP;
        result *= a;
    }
    return result;
}

// a[i]^(a[i+1]^(...)) mod m, where size[i] is the true value of that tower, capped.
long long towerFrom(const vector<long long>& a, const vector<long long>& size,
                    size_t i, long long m) {
    if (m == 1) return 0;
    if (i + 1 == a.size()) return a[i] % m;
    long long phi = totient(m);
    long long e = towerFrom(a, size, i + 1, phi);
    if (size[i + 1] >= phi) e += phi;            // the true exponent is at least phi
    return powMod(a[i], e, m);
}

// a[0]^(a[1]^(...^a[n-1])) mod m. Needs n >= 1, 1 <= a[i] <= 1e18, 1 <= m <= 1e12 or so.
long long towerMod(const vector<long long>& a, long long m) {
    vector<long long> size(a);
    for (int i = (int)a.size() - 2; i >= 0; i--) size[i] = cappedPow(a[i], size[i + 1]);
    return towerFrom(a, size, 0, m);
}
