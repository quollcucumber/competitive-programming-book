#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Bezout {
    long long g, x, y;  // a * x + b * y == g == gcd(a, b)
};

// a, b >= 0. If both are positive then |x| <= b / g and |y| <= a / g.
Bezout extGcd(long long a, long long b) {
    if (b == 0) return {a, 1, 0};  // a * 1 + 0 * 0 == a
    Bezout s = extGcd(b, a % b);   // b * s.x + (a % b) * s.y == g
    return {s.g, s.y, s.x - a / b * s.y};
}
