#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gcd-euclid/ext_gcd.hpp"

// Every solution of a * x + b * y == c is (x + k * dx, y + k * dy), k any integer.
struct Solutions {
    bool any;
    long long x, y, dx, dy;
};

// a and b may be negative or zero, but not both zero. Absolute values up to 1e18.
// If b != 0, the x returned is the smallest one that is >= 0.
Solutions solveLinear(long long a, long long b, long long c) {
    Bezout s = extGcd(llabs(a), llabs(b));
    if (c % s.g != 0) return {false, 0, 0, 0, 0};
    long long dx = b / s.g, dy = -(a / s.g);
    if (b == 0) return {true, c / a, 0, 0, dy};    // y is free
    long long period = llabs(dx);
    long long x = a < 0 ? -s.x : s.x;              // a * x == |a| * s.x
    x = (long long)((__int128)x * (c / s.g) % period);
    if (x < 0) x += period;
    long long y = (long long)(((__int128)c - (__int128)a * x) / b);
    return {true, x, y, dx, dy};
}
