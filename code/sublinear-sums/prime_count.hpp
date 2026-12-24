#pragma once
#include <bits/stdc++.h>
using namespace std;

// After construction, count(x) is the number of primes <= x for x = floor(N / k).
struct PrimeCount {
    long long N, R;                           // R = floor(sqrt(N))
    vector<long long> small, big;             // small[v] is C(v), big[k] is C(N / k)

    explicit PrimeCount(long long n) : N(n), R((long long)sqrtl((long double)n)) {
        while (R * R > N) R--;
        while ((R + 1) * (R + 1) <= N) R++;
        small.resize(R + 1);
        big.resize(R + 1);
        for (long long v = 1; v <= R; v++) small[v] = v - 1;
        for (long long k = 1; k <= R; k++) big[k] = N / k - 1;
        for (long long p = 2; p <= R; p++) {
            if (small[p] == small[p - 1]) continue;    // p was crossed out
            long long before = small[p - 1], sq = p * p;
            long long top = min(R, N / sq);            // k with N / k >= p^2
            for (long long k = 1; k <= top; k++) {
                long long kp = k * p;                  // floor((N/k) / p) = N / (kp)
                big[k] -= (kp <= R ? big[kp] : small[N / kp]) - before;
            }
            for (long long v = R; v >= sq; v--) small[v] -= small[v / p] - before;
        }
    }
    long long count(long long x) const { return x <= R ? small[x] : big[N / x]; }
};
