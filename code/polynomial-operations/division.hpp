#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/inverse.hpp"

// a = b * quotient + remainder, with remainder.size() = b.size() - 1.
// Needs b nonempty with b.back() != 0.
pair<Poly, Poly> divide(Poly a, const Poly& b) {
    int n = a.size(), m = b.size(), k = n - m + 1;   // the quotient has k coefficients
    if (k <= 0) { a.resize(m - 1); return {{}, a}; }
    Poly ra(a.rbegin(), a.rbegin() + k), rb(b.rbegin(), b.rend());
    Poly q = multiply(ra, inverse(rb, k));
    q.resize(k);
    reverse(q.begin(), q.end());
    Poly bq = multiply(b, q);
    a.resize(m - 1);
    for (int i = 0; i < m - 1; i++) a[i] = (a[i] - bq[i] + MOD) % MOD;
    return {q, a};
}
