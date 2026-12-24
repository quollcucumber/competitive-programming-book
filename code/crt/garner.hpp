#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "modular-arithmetic/inverse.hpp"

// Moduli m[i] pairwise coprime, 2 <= m[i] < 2^31, and 0 <= r[i] < m[i].
// Digits d with x == d[0] + d[1]*m[0] + d[2]*m[0]*m[1] + ..., 0 <= d[i] < m[i]. O(k^2).
vector<long long> garnerDigits(const vector<long long>& r, const vector<long long>& m) {
    int k = r.size();
    vector<long long> d(k);
    for (int i = 0; i < k; i++) {
        long long value = 0, weight = 1;  // known part of x, and m[0]*...*m[j-1], mod m[i]
        for (int j = 0; j < i; j++) {
            value = (value + d[j] % m[i] * weight) % m[i];
            weight = weight * (m[j] % m[i]) % m[i];
        }
        long long need = (r[i] - value + m[i]) % m[i];
        d[i] = need * inverseMod(weight, m[i]) % m[i];
    }
    return d;
}

// The number with these digits, modulo target, 1 <= target < 2^31.
long long digitsMod(const vector<long long>& d, const vector<long long>& m,
                    long long target) {
    long long value = 0;
    for (int i = (int)d.size() - 1; i >= 0; i--)
        value = (value * (m[i] % target) + d[i]) % target;  // Horner, from the top digit
    return value;
}
