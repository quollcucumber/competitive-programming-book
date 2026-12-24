#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"

// Product of the polynomials p[l], ..., p[r - 1], each nonempty. Empty range: 1.
vector<ll> productOf(const vector<vector<ll>>& p, int l, int r) {
    if (l == r) return {1};
    if (r - l == 1) return p[l];
    int m = (l + r) / 2;
    return multiply(productOf(p, l, m), productOf(p, m, r));
}
