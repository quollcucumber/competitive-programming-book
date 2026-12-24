#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "fft/fft.hpp"

// c[k] = sum of a[i] * b[k - i], using two transforms.
// Integer inputs. See the precision section for how large they may be.
vector<long long> multiply(const vector<long long>& a, const vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n *= 2;
    vector<cd> p(n);                             // p = a + i b
    for (size_t i = 0; i < a.size(); i++) p[i].real(a[i]);
    for (size_t i = 0; i < b.size(); i++) p[i].imag(b[i]);
    fft(p);
    for (cd& x : p) x *= x;                      // p^2 = (a^2 - b^2) + i (2 a b)
    fft(p, true);
    vector<long long> c(need);
    for (int i = 0; i < need; i++) c[i] = llround(p[i].imag() / 2);
    return c;
}
