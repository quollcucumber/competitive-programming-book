#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "modular-arithmetic/mint.hpp"

// Inverses of all a[i], using a single call to inverse(). Every a[i] must be nonzero.
vector<mint> batchInverse(const vector<mint>& a) {
    int n = a.size();
    vector<mint> before(n + 1, 1);        // before[i] = a[0] * ... * a[i-1]
    for (int i = 0; i < n; i++) before[i + 1] = before[i] * a[i];
    vector<mint> inv(n);
    mint t = before[n].inverse();         // 1 / (a[0] * ... * a[i]) in the loop
    for (int i = n - 1; i >= 0; i--) {
        inv[i] = t * before[i];           // everything except a[i] cancels
        t *= a[i];
    }
    return inv;
}
