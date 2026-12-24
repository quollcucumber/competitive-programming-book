#pragma once
#include <bits/stdc++.h>
using namespace std;

// tau, sigma and phi for every 1 <= x <= n, in O(n).
struct MultiplicativeSieve {
    vector<int> primes, low, phi, tau;  // low[x] = largest power of spf(x) dividing x
    vector<long long> sigma;

    // n >= 1
    MultiplicativeSieve(int n) : low(n + 1), phi(n + 1), tau(n + 1), sigma(n + 1) {
        low[1] = phi[1] = tau[1] = sigma[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (low[i] == 0) {                       // i is prime
                primes.push_back(i);
                low[i] = i, phi[i] = i - 1, tau[i] = 2, sigma[i] = i + 1;
            }
            for (int p : primes) {
                if ((long long)p * i > n) break;
                int x = p * i;
                if (i % p != 0) {                    // p is new: multiply f(p) and f(i)
                    low[x] = p;
                    phi[x] = phi[p] * phi[i];
                    tau[x] = tau[p] * tau[i];
                    sigma[x] = sigma[p] * sigma[i];
                    continue;
                }
                low[x] = low[i] * p;
                int rest = x / low[x];
                if (rest > 1) {                      // two coprime parts, both known
                    phi[x] = phi[low[x]] * phi[rest];
                    tau[x] = tau[low[x]] * tau[rest];
                    sigma[x] = sigma[low[x]] * sigma[rest];
                } else {                             // x is a power of p
                    phi[x] = phi[i] * p;
                    tau[x] = tau[i] + 1;
                    sigma[x] = sigma[i] * p + 1;
                }
                break;                               // p == spf(i), as in the linear sieve
            }
        }
    }
};
