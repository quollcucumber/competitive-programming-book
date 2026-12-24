#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Fraction { long long p, q; };          // the number p/q, with q > 0

// p1/q1 < p2/q2 exactly when p1*q2 < p2*q1, because q1*q2 > 0. No rounding.
bool smaller(const Fraction& x, const Fraction& y) {
    return (__int128)x.p * y.q < (__int128)y.p * x.q;
}

// Positions 0..n-1, largest value first, ties broken by smaller position.
vector<int> orderByValueDescending(const vector<int>& a) {
    vector<int> id(a.size());
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) {
        if (a[i] != a[j]) return a[i] > a[j];
        return i < j;
    });
    return id;
}
