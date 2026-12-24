#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "walsh-hadamard/subset.hpp"

// e[S] = sum over all ways to split S into nonempty parts (order ignored) of the
// product of f over the parts. f[0] is ignored, e[0] = 1. Size 2^m.
vector<ll> setExp(const vector<ll>& f) {
    vector<ll> e = {1};
    for (size_t bit = 1; bit < f.size(); bit *= 2) {
        // masks in [bit, 2 bit): choose the part that contains the new highest element
        vector<ll> part(f.begin() + bit, f.begin() + 2 * bit);
        vector<ll> upper = subsetConvolve(part, e);
        e.insert(e.end(), upper.begin(), upper.end());
    }
    return e;
}
