#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "linear-recurrences/berlekamp_massey.hpp"

vector<long long> multiplyPoly(const vector<long long>& a, const vector<long long>& b) {
    vector<long long> c(a.size() + b.size() - 1, 0);  // replace by NTT for large sizes
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++) c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
    return c;
}

// Coefficient of x^n in P(x) / Q(x). Needs Q[0] != 0 and P not empty.
long long coefficientOfFraction(vector<long long> P, vector<long long> Q, long long n) {
    for (; n > 0; n /= 2) {
        vector<long long> R = Q;  // R(x) = Q(-x)
        for (size_t i = 1; i < R.size(); i += 2) R[i] = (MOD - R[i]) % MOD;
        vector<long long> top = multiplyPoly(P, R), bottom = multiplyPoly(Q, R);
        P.clear(), Q.clear();
        for (size_t i = n % 2; i < top.size(); i += 2) P.push_back(top[i]);
        for (size_t i = 0; i < bottom.size(); i += 2) Q.push_back(bottom[i]);
        if (P.empty()) return 0;
    }
    return P[0] * power(Q[0], MOD - 2) % MOD;
}

// Same input as kitamasa.
long long bostanMori(const vector<long long>& c, const vector<long long>& first,
                     long long n) {
    int d = c.size();
    if (d == 0) return 0;
    vector<long long> Q = {1};
    for (long long x : c) Q.push_back((MOD - x) % MOD);  // Q = 1 - c0 x - c1 x^2 - ...
    vector<long long> P = multiplyPoly({first.begin(), first.begin() + d}, Q);
    P.resize(d);  // all higher coefficients of A(x) Q(x) are zero
    return coefficientOfFraction(P, Q, n);
}
