#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "linear-recurrences/berlekamp_massey.hpp"

// a[i] = c[0] a[i-1] + ... + c[d-1] a[i-d] for i >= d, where d = c.size().
// first must hold at least a[0..d-1]. Returns a[n] in O(d^2 log n).
long long kitamasa(const vector<long long>& c, const vector<long long>& first,
                   long long n) {
    int d = c.size();
    if (d == 0) return 0;
    // Polynomials of degree < d, coefficient of x^i at index i, reduced with
    // x^d = c[0] x^(d-1) + c[1] x^(d-2) + ... + c[d-1].
    auto reduce = [&](vector<long long> p) {
        for (int i = (int)p.size() - 1; i >= d; i--)
            for (int j = 0; j < d; j++)
                p[i - 1 - j] = (p[i - 1 - j] + p[i] * c[j]) % MOD;
        p.resize(d);
        return p;
    };
    vector<long long> r = {1};  // x^0
    r = reduce(r);
    for (int b = 62; b >= 0; b--) {
        vector<long long> sq(2 * d, 0);
        int up = n >> b & 1;    // squaring, and one more x if this bit is set
        for (int i = 0; i < d; i++)
            for (int j = 0; j < d; j++)
                sq[i + j + up] = (sq[i + j + up] + r[i] * r[j]) % MOD;
        r = reduce(sq);
    }
    long long answer = 0;
    for (int i = 0; i < d; i++) answer = (answer + r[i] * first[i]) % MOD;
    return answer;
}
