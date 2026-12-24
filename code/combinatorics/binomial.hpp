#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;  // must be a prime larger than every n you use

long long power(long long base, long long exp) {  // base^exp mod MOD, exp >= 0
    long long result = 1;
    for (base %= MOD; exp > 0; exp /= 2) {
        if (exp % 2) result = result * base % MOD;
        base = base * base % MOD;
    }
    return result;
}

struct Binomial {
    vector<long long> fact, inv;  // inv[i] is the inverse of i! modulo MOD
    // Allows 0 <= n <= maxN in choose(n, k).
    explicit Binomial(int maxN) : fact(maxN + 1, 1), inv(maxN + 1) {
        for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;
        inv[maxN] = power(fact[maxN], MOD - 2);
        for (int i = maxN; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    }
    long long choose(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] * inv[k] % MOD * inv[n - k] % MOD;
    }
};
