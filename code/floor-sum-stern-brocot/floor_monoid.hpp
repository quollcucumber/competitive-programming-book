#pragma once
#include <bits/stdc++.h>
using namespace std;

template <class T> T monoidPow(T x, long long e) {
    T r{};                                    // T{} must be the identity
    for (; e > 0; e >>= 1, x = x * x)
        if (e & 1) r = r * x;
    return r;
}

// Walk below y = (a*x + b) / m. The path starts with floor(b / m) copies of U; then,
// for x = 1..n: enough copies of U to reach height floor((a*x + b) / m), then one R.
// Returns the product of all moves in order. Needs n >= 0, m >= 1, a, b >= 0.
template <class T>
T floorPath(long long n, long long m, long long a, long long b, T U, T R) {
    T pre = monoidPow(U, b / m);
    b %= m;
    if (n == 0) return pre;
    if (a >= m) return pre * floorPath(n, m, a % m, b, U, monoidPow(U, a / m) * R);
    long long c = (long long)(((__int128)a * n + b) / m);       // number of U left
    if (c == 0) return pre * monoidPow(R, n);
    // The j-th U comes after floor((m*j - b - 1) / a) copies of R.
    long long first = (m - b - 1) / a;
    long long after = n - (long long)(((__int128)m * c - b - 1) / a);
    return pre * monoidPow(R, first) * U *
           floorPath(c - 1, a, m, (m - b - 1) % a, R, U) * monoidPow(R, after);
}

// What we keep about a piece of path: moves right, moves up, and three sums over its R
// moves, where y is the height reached and x the number of R so far, this one included.
struct PathSums {
    static constexpr long long P = 998244353;
    long long x = 0, y = 0, sy = 0, sxy = 0, syy = 0;
    PathSums operator*(const PathSums& o) const {
        PathSums r;
        r.x = (x + o.x) % P;
        r.y = (y + o.y) % P;
        r.sy = (sy + o.sy + y * o.x) % P;                       // each y grows by our y
        long long sx = o.x * (o.x + 1) / 2 % P;                 // 1 + 2 + ... + o.x
        r.sxy = (sxy + o.sxy + x * o.sy + y * sx % P + x * y % P * o.x) % P;
        r.syy = (syy + o.syy + 2 * y * o.sy + y * y % P * o.x) % P;
        return r;
    }
    static PathSums up() { PathSums s; s.y = 1; return s; }
    static PathSums right() { PathSums s; s.x = 1; return s; }
};
