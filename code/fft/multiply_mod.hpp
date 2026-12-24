#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "fft/fft.hpp"

// Splits x, taken modulo m, into parts with x = low + high * 2^15 (mod m).
// Both parts are at most 2^14 in absolute value when m <= 2^30.
pair<int, int> splitCentred(long long x, long long m) {
    if (2 * x >= m) x -= m;                      // now -m/2 <= x < m/2
    int high = (x + (1 << 14)) >> 15;            // nearest integer to x / 2^15
    return {x - high * (1LL << 15), high};
}

// a * b modulo any m <= 2^30. Entries must be in [0, m).
vector<long long> multiplyMod(const vector<long long>& a, const vector<long long>& b,
                              long long m) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n *= 2;
    vector<cd> p(n), lo(n), hi(n);
    for (size_t i = 0; i < a.size(); i++) {
        auto [low, high] = splitCentred(a[i], m);
        p[i] = cd(low, high);
    }
    for (size_t i = 0; i < b.size(); i++) {
        auto [low, high] = splitCentred(b[i], m);
        lo[i] = low;
        hi[i] = high;
    }
    fft(p); fft(lo); fft(hi);
    for (int i = 0; i < n; i++) lo[i] *= p[i], hi[i] *= p[i];
    fft(lo, true);                               // aLow*bLow  + i aHigh*bLow
    fft(hi, true);                               // aLow*bHigh + i aHigh*bHigh
    vector<long long> c(need);
    for (int i = 0; i < need; i++) {
        long long low = llround(lo[i].real()) % m;
        long long mid = (llround(lo[i].imag()) + llround(hi[i].real())) % m;
        long long high = llround(hi[i].imag()) % m;
        c[i] = ((high * (1 << 15) + mid) % m * (1 << 15) + low) % m;
        if (c[i] < 0) c[i] += m;
    }
    return c;
}
