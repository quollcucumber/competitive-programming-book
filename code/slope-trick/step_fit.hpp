#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "slope-trick/slope_trick.hpp"

// Minimises the sum of |b[i] - a[i]| subject to lo <= b[i+1] - b[i] <= hi.
// Needs lo <= hi, and n * max(|lo|, |hi|) must fit. Returns {cost, b}.
pair<long long, vector<long long>> stepFit(const vector<long long>& a, long long lo,
                                           long long hi) {
    int n = a.size();
    SlopeTrick f;
    vector<long long> b(n);
    for (int i = 0; i < n; i++) {
        if (i > 0) f.window(lo, hi);
        f.addAbs(a[i]);
        b[i] = f.left();                       // one lowest point of f
    }
    for (int i = n - 2; i >= 0; i--) b[i] = clamp(b[i], b[i + 1] - hi, b[i + 1] - lo);
    return {f.low, b};
}
