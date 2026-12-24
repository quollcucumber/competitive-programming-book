#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128;

struct Half { ll a, b, c; };                    // all (x, y) with a*x + b*y + c >= 0

// The points on the left of the ray from (px, py) towards (qx, qy).
Half leftOf(ll px, ll py, ll qx, ll qy) {
    ll a = py - qy, b = qx - px;
    return {a, b, -(a * px + b * py)};
}
i128 turn(const Half& f, const Half& g) { return (i128)f.a * g.b - (i128)f.b * g.a; }

// If turn(f, g) > 0: has the sign of h at the point where the borders of f and g cross.
i128 valueAt(const Half& f, const Half& g, const Half& h) {
    return turn(g, h) * f.c + turn(h, f) * g.c + turn(f, g) * h.c;
}
bool lowerHalf(const Half& f) { return f.b < 0 || (f.b == 0 && f.a < 0); }
bool sameDirection(const Half& f, const Half& g) {
    return turn(f, g) == 0 && lowerHalf(f) == lowerHalf(g);
}
