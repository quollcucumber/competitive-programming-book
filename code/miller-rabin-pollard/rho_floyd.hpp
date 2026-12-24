#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "miller-rabin-pollard/miller_rabin.hpp"

// n must be composite. Returns a factor d with 1 < d < n.
ull rhoFloyd(ull n) {
    if (n % 2 == 0) return 2;
    for (ull c = 1;; c++) {
        auto f = [&](ull x) { return (ull)(((unsigned __int128)x * x + c) % n); };
        ull x = 2, y = 2, g = 1;
        while (g == 1) {
            x = f(x);                         // one step
            y = f(f(y));                      // two steps
            g = __gcd(x > y ? x - y : y - x, n);
        }
        if (g != n) return g;                 // g == n: all primes met at once, new c
    }
}
