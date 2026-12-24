#pragma once
#include <bits/stdc++.h>
using namespace std;

// Prefix sums of mu and phi at N and at every floor(N / k). Values of the phi sum are
// kept modulo 2^64, which is exact as long as the true sum is below 2^64 (N <= 7e9).
struct DuSieve {
    using ull = unsigned long long;
    long long N, L;                           // sums up to L come from a linear sieve
    vector<long long> smallMu, bigMu;         // big[k] is the sum up to floor(N / k)
    vector<ull> smallPhi, bigPhi;

    explicit DuSieve(long long n) : N(n) {    // n >= 1
        L = max<long long>(1, (long long)pow((double)n, 2.0 / 3));
        L = min(max(L, (long long)sqrtl((long double)n) + 1), n);
        smallMu.assign(L + 1, 0);
        smallPhi.assign(L + 1, 0);
        smallMu[1] = smallPhi[1] = 1;
        vector<int> primes;
        for (long long i = 2; i <= L; i++) {
            if (!smallPhi[i]) { primes.push_back(i); smallMu[i] = -1; smallPhi[i] = i - 1; }
            for (int p : primes) {
                if (i * p > L) break;
                if (i % p == 0) { smallPhi[i * p] = smallPhi[i] * p; break; }
                smallMu[i * p] = -smallMu[i];
                smallPhi[i * p] = smallPhi[i] * (p - 1);
            }
        }
        for (long long i = 2; i <= L; i++) {
            smallMu[i] += smallMu[i - 1];
            smallPhi[i] += smallPhi[i - 1];
        }
        long long K = N / (L + 1);            // floor(N / k) > L exactly for k <= K
        bigMu.assign(K + 1, 0);
        bigPhi.assign(K + 1, 0);
        for (long long k = K; k >= 1; k--) {  // small arguments first
            long long x = N / k;
            long long m = 1;
            ull f = x % 2 ? (ull)x * ((x + 1) / 2) : (ull)(x / 2) * (x + 1);
            for (long long l = 2, r; l <= x; l = r + 1) {
                long long q = x / l;
                r = x / q;
                m -= (r - l + 1) * sumMu(q);
                f -= (ull)(r - l + 1) * sumPhi(q);
            }
            bigMu[k] = m;
            bigPhi[k] = f;
        }
    }
    // x must be floor(N / k) for some k >= 1. For x > L, floor(N / x) gives k back.
    long long sumMu(long long x) const { return x <= L ? smallMu[x] : bigMu[N / x]; }
    ull sumPhi(long long x) const { return x <= L ? smallPhi[x] : bigPhi[N / x]; }
};
