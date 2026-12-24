#pragma once
#include <bits/stdc++.h>
using namespace std;

// 0 <= a, b < m <= 9e18. The product is computed in 128 bits.
long long mulMod(long long a, long long b, long long m) {
    return (long long)((__int128)a * b % m);
}

// a^e mod m for any a, e >= 0, 1 <= m <= 9e18.
long long powMod(long long a, long long e, long long m) {
    long long result = 1 % m;             // 1 % m so that m == 1 gives 0
    a %= m;
    if (a < 0) a += m;
    while (e > 0) {
        if (e & 1) result = mulMod(result, a, m);
        a = mulMod(a, a, m);              // a, a^2, a^4, a^8, ...
        e >>= 1;
    }
    return result;
}
