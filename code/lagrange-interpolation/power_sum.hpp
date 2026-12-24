#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lagrange-interpolation/consecutive.hpp"

// 1^k + 2^k + ... + n^k modulo MOD, for n >= 0 and 0 <= k < MOD - 2. O(k) apart from
// one power() call per prime up to k + 1.
ll powerSum(ll n, int k) {
    int d = k + 1;                               // the sum is a polynomial of degree d
    vector<ll> pw(d + 1, 0);                     // pw[i] = i^k
    vector<int> primes;
    pw[1] = 1;
    for (int i = 2; i <= d; i++) {
        if (pw[i] == 0) {                        // no smaller factor found: i is prime
            pw[i] = power(i, k);
            primes.push_back(i);
        }
        for (int p : primes) {
            if ((ll)i * p > d) break;
            pw[i * p] = pw[i] * pw[p] % MOD;
            if (i % p == 0) break;
        }
    }
    vector<ll> ys(d + 1, 0);                     // ys[i] = 1^k + ... + i^k
    for (int i = 1; i <= d; i++) ys[i] = (ys[i - 1] + pw[i]) % MOD;
    return evaluateConsecutive(ys, n);
}
