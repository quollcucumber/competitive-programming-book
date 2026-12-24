#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "walsh-hadamard/transforms.hpp"

// c[k] = sum of a[i] * b[j] over all i, j with (i op j) = k. Sizes equal, 2^m.
template <class Transform>
vector<ll> convolve(vector<ll> a, vector<ll> b, Transform transform) {
    transform(a, false);
    transform(b, false);
    for (size_t i = 0; i < a.size(); i++) a[i] = a[i] * b[i] % MOD;
    transform(a, true);
    return a;
}
vector<ll> xorConvolve(const vector<ll>& a, const vector<ll>& b) {
    return convolve(a, b, xorTransform);
}
vector<ll> orConvolve(const vector<ll>& a, const vector<ll>& b) {
    return convolve(a, b, orTransform);
}
vector<ll> andConvolve(const vector<ll>& a, const vector<ll>& b) {
    return convolve(a, b, andTransform);
}
