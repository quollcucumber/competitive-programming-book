#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mobius-inversion/mobius_sieve.hpp"

using Arr = vector<long long>;                // index 1..n is used, index 0 is ignored

// h(m) = sum of f(d) * g(m / d) over the divisors d of m. Equal sizes.
Arr dirichlet(const Arr& f, const Arr& g) {
    int n = (int)f.size() - 1;
    Arr h(n + 1, 0);
    for (int d = 1; d <= n; d++)
        for (int k = 1; d * (long long)k <= n; k++) h[d * k] += f[d] * g[k];
    return h;
}

// The h with g * h = f, where g[1] = 1 (all arithmetic stays in integers).
Arr dirichletDivide(Arr f, const Arr& g) {
    int n = (int)f.size() - 1;
    for (int d = 1; d <= n; d++)              // f[d] is final when we arrive at d
        for (int k = 2; d * (long long)k <= n; k++) f[d * k] -= f[d] * g[k];
    return f;
}
