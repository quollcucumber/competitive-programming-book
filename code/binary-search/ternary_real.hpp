#pragma once
#include <bits/stdc++.h>
using namespace std;

// f strictly decreases and then strictly increases on [lo, hi].
// Either part may be missing. Returns a point close to the minimum.
template <class F>
double ternaryMin(double lo, double hi, F f) {
    for (int step = 0; step < 100; step++) {   // each step keeps 2/3 of the range
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2;
}
