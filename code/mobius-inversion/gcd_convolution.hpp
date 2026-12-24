#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "mobius-inversion/divisor_transforms.hpp"

const long long GMOD = 998244353;

// c[g] = sum of a[i] * b[j] over gcd(i, j) = g. Indices 1..n, equal sizes, values < GMOD.
vector<long long> gcdConvolution(vector<long long> a, vector<long long> b) {
    sumOverMultiples(a);
    sumOverMultiples(b);
    for (size_t i = 0; i < a.size(); i++) a[i] = a[i] % GMOD * (b[i] % GMOD) % GMOD;
    undoMultiples(a);
    for (auto& x : a) x = (x % GMOD + GMOD) % GMOD;
    return a;
}

// c[m] = sum of a[i] * b[j] over lcm(i, j) = m. Larger lcms are dropped.
vector<long long> lcmConvolution(vector<long long> a, vector<long long> b) {
    sumOverDivisors(a);
    sumOverDivisors(b);
    for (size_t i = 0; i < a.size(); i++) a[i] = a[i] % GMOD * (b[i] % GMOD) % GMOD;
    undoDivisors(a);
    for (auto& x : a) x = (x % GMOD + GMOD) % GMOD;
    return a;
}
