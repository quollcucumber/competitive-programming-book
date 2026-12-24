#pragma once
#include <bits/stdc++.h>
using namespace std;

// Binomials modulo a small prime p, for n and k up to about 10^18.
struct LucasBinomial {
    long long p;
    vector<long long> fact, inverse;  // for the numbers 0 .. p-1

    explicit LucasBinomial(int prime) : p(prime), fact(p, 1), inverse(p, 1) {
        for (int i = 2; i < p; i++) {
            fact[i] = fact[i - 1] * i % p;
            // p = q*i + r gives 1/i = -q/r (mod p), and r < i is already known
            inverse[i] = (p - p / i) * inverse[p % i] % p;
        }
        for (int i = 2; i < p; i++)  // turn 1/i into 1/i!
            inverse[i] = inverse[i - 1] * inverse[i] % p;
    }
    long long choose(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        long long result = 1;
        while (n > 0) {
            long long a = n % p, b = k % p;  // the lowest base-p digits
            if (b > a) return 0;
            result = result * fact[a] % p * inverse[b] % p * inverse[a - b] % p;
            n /= p, k /= p;
        }
        return result;
    }
};
