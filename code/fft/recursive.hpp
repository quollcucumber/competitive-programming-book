#pragma once
#include <bits/stdc++.h>
using namespace std;

using cd = complex<double>;

// Values of the polynomial a at w^0, w^1, ..., w^(n-1), where w = e^(2 pi i / n)
// (or w = e^(-2 pi i / n) if inverse). n = a.size() must be a power of two.
vector<cd> fftRecursive(const vector<cd>& a, bool inverse = false) {
    int n = a.size();
    if (n == 1) return a;
    vector<cd> even(n / 2), odd(n / 2);
    for (int i = 0; i < n / 2; i++) {
        even[i] = a[2 * i];
        odd[i] = a[2 * i + 1];
    }
    even = fftRecursive(even, inverse);
    odd = fftRecursive(odd, inverse);
    vector<cd> y(n);
    double angle = (inverse ? -2 : 2) * acos(-1.0) / n;
    for (int k = 0; k < n / 2; k++) {
        cd t = polar(1.0, angle * k) * odd[k];   // w^k * O(w^(2k))
        y[k] = even[k] + t;
        y[k + n / 2] = even[k] - t;              // because w^(k + n/2) = -w^k
    }
    return y;
}

// c[k] = sum of a[i] * b[k - i]. Integers; see the precision section for how large.
vector<long long> multiplyRecursive(const vector<long long>& a,
                                    const vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n *= 2;
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);                                // pad with zeros
    fb.resize(n);
    fa = fftRecursive(fa);
    fb = fftRecursive(fb);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fa = fftRecursive(fa, true);
    vector<long long> c(need);
    for (int i = 0; i < need; i++) c[i] = llround(fa[i].real() / n);
    return c;
}
