#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll MOD = 998244353;                    // any odd modulus works for these

// All sizes are 2^m, entries in [0, MOD). Every loop pairs index i (bit off)
// with index i + bit (bit on).
template <class Op>
void eachPair(vector<ll>& a, Op op) {
    for (size_t bit = 1; bit < a.size(); bit *= 2)
        for (size_t i = 0; i < a.size(); i++)
            if (!(i & bit)) op(a[i], a[i + bit]);
}
void addTo(ll& x, ll y) { x += y; if (x >= MOD) x -= MOD; }
void subFrom(ll& x, ll y) { x -= y; if (x < 0) x += MOD; }

void orTransform(vector<ll>& a, bool inverse = false) {     // sums over submasks
    if (!inverse) eachPair(a, [](ll& x, ll& y) { addTo(y, x); });
    else eachPair(a, [](ll& x, ll& y) { subFrom(y, x); });
}
void andTransform(vector<ll>& a, bool inverse = false) {    // sums over supermasks
    if (!inverse) eachPair(a, [](ll& x, ll& y) { addTo(x, y); });
    else eachPair(a, [](ll& x, ll& y) { subFrom(x, y); });
}
void xorTransform(vector<ll>& a, bool inverse = false) {    // Walsh-Hadamard
    eachPair(a, [](ll& x, ll& y) {
        ll u = x, v = y;
        addTo(x, v);
        subFrom(u, v);
        y = u;
    });
    if (inverse) {                               // divide by a.size() = 2^m
        for (size_t s = a.size(); s > 1; s /= 2)
            for (ll& x : a) x = x % 2 ? (x + MOD) / 2 : x / 2;
    }
}
