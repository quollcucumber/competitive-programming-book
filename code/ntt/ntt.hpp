#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr int MOD = 998244353;                   // 119 * 2^23 + 1, primitive root 3

ll power(ll base, ll exponent, ll mod = MOD) {   // exponent >= 0
    ll result = 1;
    for (base %= mod; exponent > 0; exponent /= 2) {
        if (exponent & 1) result = result * base % mod;
        base = base * base % mod;
    }
    return result;
}

// In place, a.size() a power of two dividing M - 1, entries in [0, M).
// M must be a prime with primitive root 3.
template <int M = MOD>
void ntt(vector<ll>& a, bool inverse = false) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {         // bit reversal
        int bit = n / 2;
        for (; j & bit; bit /= 2) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int half = 1; half < n; half *= 2) {
        ll w = power(3, (M - 1) / (2 * half), M);   // order exactly 2 * half
        vector<ll> root(half, 1);
        for (int k = 1; k < half; k++) root[k] = root[k - 1] * w % M;
        for (int start = 0; start < n; start += 2 * half) {
            for (int k = start; k < start + half; k++) {
                ll u = a[k], v = a[k + half] * root[k - start] % M;
                a[k] = u + v < M ? u + v : u + v - M;
                a[k + half] = u >= v ? u - v : u - v + M;
            }
        }
    }
    if (inverse) {
        reverse(a.begin() + 1, a.end());
        ll scale = power(n, M - 2, M);
        for (ll& x : a) x = x * scale % M;
    }
}

template <int M = MOD>
vector<ll> multiply(vector<ll> a, vector<ll> b) {   // entries in [0, M)
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    if (min(a.size(), b.size()) <= 16) {         // short input: schoolbook is faster
        vector<ll> c(need);
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = 0; j < b.size(); j++) c[i + j] = (c[i + j] + a[i] * b[j]) % M;
        return c;
    }
    while (n < need) n *= 2;
    a.resize(n); b.resize(n);
    ntt<M>(a); ntt<M>(b);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % M;
    ntt<M>(a, true);
    a.resize(need);
    return a;
}
