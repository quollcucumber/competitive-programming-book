#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "miller-rabin-pollard/miller_rabin.hpp"

// n must be composite. Returns a factor d with 1 < d < n.
ull rhoBrent(ull n) {
    if (n % 2 == 0) return 2;
    const int B = 128;                        // differences multiplied per gcd
    for (ull c = 1;; c++) {
        auto f = [&](ull v) { return (ull)(((unsigned __int128)v * v + c) % n); };
        auto diff = [](ull u, ull v) { return u > v ? u - v : v - u; };
        ull x = 2, y = 2, back = 2, g = 1, q = 1;
        for (ull len = 1; g == 1; len *= 2) {
            x = y;                            // x stands still, y walks len steps
            for (ull done = 0; done < len && g == 1; done += B) {
                back = y;                     // remember where this batch began
                for (ull i = 0; i < min<ull>(B, len - done); i++) {
                    y = f(y);
                    q = mulMod(q, diff(x, y), n);
                }
                g = __gcd(q, n);              // gcd(0, n) = n
            }
        }
        if (g == n) {                         // overshot: replay the last batch slowly
            g = 1;
            while (g == 1) {
                back = f(back);
                g = __gcd(diff(x, back), n);
            }
        }
        if (g != n) return g;
    }
}
