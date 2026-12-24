#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "gcd-euclid/ext_gcd.hpp"

// The x in [0, m) with a * x == 1 (mod m), or -1 if there is none. Any m >= 1.
long long inverseMod(long long a, long long m) {
    a %= m;
    if (a < 0) a += m;
    Bezout s = extGcd(a, m);              // a * s.x + m * s.y == s.g
    if (s.g != 1) return -1;
    long long x = s.x % m;
    return x < 0 ? x + m : x;
}
