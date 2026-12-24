#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// a / b rounded down and rounded up. Needs b > 0. Works for negative a.
ll floorDiv(ll a, ll b) { return a / b - (a % b < 0); }
ll ceilDiv(ll a, ll b) { return a / b + (a % b > 0); }

// min(a * b, cap) without overflow. Needs a, b, cap >= 0.
ll mulCapped(ll a, ll b, ll cap) {
    __int128 product = (__int128)a * b;  // up to 127 bits, always enough here
    return product > cap ? cap : (ll)product;
}

// The largest r with r * r <= x. Needs 0 <= x <= 4e18.
ll intSqrt(ll x) {
    ll r = (ll)sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}
