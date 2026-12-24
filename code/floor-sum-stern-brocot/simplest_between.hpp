#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "floor-sum-stern-brocot/stern_brocot.hpp"

// The fraction x with a < x < b whose denominator is smallest, and among those the one
// with the smallest numerator. Needs 0 <= a < b, b finite.
Frac simplestBetween(Frac a, Frac b) {
    long long k = a.p / a.q;                  // floor(a)
    if ((__int128)(k + 1) * b.q < b.p) return {k + 1, 1};       // an integer fits
    // Every candidate lies in (k, k + 1], so subtract k and turn upside down.
    a.p -= k * a.q;
    b.p -= k * b.q;
    if (a.p == 0) {                           // want q with 1/q < b, so q > b.q / b.p
        long long q = b.q / b.p + 1;
        return {k * q + 1, q};
    }
    Frac r = simplestBetween({b.q, b.p}, {a.q, a.p});
    return {k * r.p + r.q, r.p};
}
