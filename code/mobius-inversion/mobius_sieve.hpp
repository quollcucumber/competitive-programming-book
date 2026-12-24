#pragma once
#include <bits/stdc++.h>
using namespace std;

// mu[0..n], n >= 0. mu[0] is set to 0 and means nothing.
vector<int> mobiusSieve(int n) {
    vector<int> mu(n + 1, 0), primes;
    vector<bool> composite(n + 1, false);
    if (n >= 1) mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!composite[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            if ((long long)i * p > n) break;
            composite[i * p] = true;
            if (i % p == 0) break;            // p divides i*p twice: mu stays 0
            mu[i * p] = -mu[i];               // one new prime: the sign flips
        }
    }
    return mu;
}
