#pragma once
#include <bits/stdc++.h>
using namespace std;

// a, b >= 0. gcdOf(0, 0) == 0 by convention.
long long gcdOf(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// Divides before multiplying. The result itself must still fit in a long long.
long long lcmOf(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return a / gcdOf(a, b) * b;
}
