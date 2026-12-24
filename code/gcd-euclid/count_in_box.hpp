#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gcd-euclid/diophantine.hpp"

long long floorDiv(long long a, long long b) {  // b != 0, rounds towards minus infinity
    long long q = a / b;
    return a % b != 0 && (a < 0) != (b < 0) ? q - 1 : q;
}
long long ceilDiv(long long a, long long b) {   // b != 0, rounds towards plus infinity
    long long q = a / b;
    return a % b != 0 && (a < 0) == (b < 0) ? q + 1 : q;
}

// Shrinks [kLow, kHigh] to the k with low <= start + k * step <= high.
void restrictK(long long start, long long step, long long low, long long high,
               long long& kLow, long long& kHigh) {
    if (step == 0) {
        if (start < low || start > high) kHigh = kLow - 1;  // no k works
        return;                                             // or else every k does
    }
    long long p = low - start, q = high - start;
    if (step < 0) swap(p, q);
    kLow = max(kLow, ceilDiv(p, step));
    kHigh = min(kHigh, floorDiv(q, step));
}

// Solutions of a * x + b * y == c with xLow <= x <= xHigh and yLow <= y <= yHigh.
// Not both a and b zero. Bounds and coefficients up to 1e18 in absolute value.
long long countInBox(long long a, long long b, long long c, long long xLow, long long xHigh,
                     long long yLow, long long yHigh) {
    Solutions s = solveLinear(a, b, c);
    if (!s.any || xLow > xHigh || yLow > yHigh) return 0;
    long long kLow = -4e18, kHigh = 4e18;
    restrictK(s.x, s.dx, xLow, xHigh, kLow, kHigh);
    restrictK(s.y, s.dy, yLow, yHigh, kLow, kHigh);
    return max(0LL, kHigh - kLow + 1);
}
