#pragma once
#include <bits/stdc++.h>
using namespace std;

// The function x -> (k * x + b) mod P, with 0 <= k, b < P.
struct Affine {
    static constexpr long long P = 998244353;
    struct T { long long k, b; };
    static T e() { return {1, 0}; }  // x -> x
    static T op(const T& f, const T& g) {  // first f, then g: g(f(x))
        return {g.k * f.k % P, (g.k * f.b + g.b) % P};
    }
};
