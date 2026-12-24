#pragma once
#include <bits/stdc++.h>
using namespace std;

struct LinearSieve {
    vector<int> spf;     // spf[x] = smallest prime factor of x, for 2 <= x <= n
    vector<int> primes;  // increasing

    LinearSieve(int n) : spf(n + 1, 0) {  // n >= 0
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) spf[i] = i, primes.push_back(i);
            for (int p : primes) {
                if (p > spf[i] || (long long)p * i > n) break;
                spf[p * i] = p;           // each composite is written exactly once
            }
        }
    }

    // 1 <= x <= n. Pairs (prime, exponent) in O(log x).
    vector<pair<int, int>> factorise(int x) const {
        vector<pair<int, int>> result;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            result.push_back({p, e});
        }
        return result;
    }
};
