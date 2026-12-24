#pragma once
#include <bits/stdc++.h>
using namespace std;

using Poly = vector<long long>;
const long long KMOD = 998244353;

// Product of two polynomials with n coefficients each (index = power of x),
// n a power of two, coefficients in [0, KMOD). The result has 2n entries.
Poly karatsuba(const Poly& a, const Poly& b) {
    int n = a.size();
    Poly res(2 * n, 0);
    if (n <= 32) {  // the schoolbook method is faster for small sizes
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) res[i + j] = (res[i + j] + a[i] * b[j]) % KMOD;
        return res;
    }
    int h = n / 2;
    Poly a0(a.begin(), a.begin() + h), a1(a.begin() + h, a.end());
    Poly b0(b.begin(), b.begin() + h), b1(b.begin() + h, b.end());
    Poly low = karatsuba(a0, b0), high = karatsuba(a1, b1);
    for (int i = 0; i < h; i++) {
        a0[i] = (a0[i] + a1[i]) % KMOD;
        b0[i] = (b0[i] + b1[i]) % KMOD;
    }
    Poly mid = karatsuba(a0, b0);   // (a0 + a1)(b0 + b1)
    for (int i = 0; i < n; i++) {
        res[i] += low[i];
        res[i + n] += high[i];
        res[i + h] += mid[i] - low[i] - high[i];
    }
    for (auto& x : res) x = (x % KMOD + KMOD) % KMOD;
    return res;
}

// Product of polynomials of any nonzero lengths.
Poly multiply(Poly a, Poly b) {
    size_t need = a.size() + b.size() - 1, n = 1;
    while (n < max(a.size(), b.size())) n *= 2;
    a.resize(n), b.resize(n);
    Poly c = karatsuba(a, b);
    c.resize(need);
    return c;
}
