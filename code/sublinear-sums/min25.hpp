#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

// Sum of a multiplicative f over 1..N, modulo MOD, where f(p) = A*p + B at primes and
// value(p, e) returns f(p^e) in [0, MOD) for e >= 1.
struct Min25 {
    long long N, R, A, B;
    function<long long(long long, int)> value;
    vector<long long> primes;                 // all primes <= R
    vector<long long> cnt[2], sum[2];         // [0][v]: up to v, [1][k]: up to N / k
    vector<long long> F[2];                   // sum of f over primes, same indexing

    Min25(long long n, long long a, long long b, function<long long(long long, int)> val)
        : N(n), R((long long)sqrtl((long double)n)), A(a), B(b), value(val) {
        while (R * R > N) R--;
        while ((R + 1) * (R + 1) <= N) R++;
        for (int s = 0; s < 2; s++) {
            cnt[s].resize(R + 1); sum[s].resize(R + 1); F[s].resize(R + 1);
            for (long long i = 1; i <= R; i++) {
                long long v = (s ? N / i : i) % MOD;
                cnt[s][i] = (v - 1 + MOD) % MOD;                        // 1 for 2..v
                sum[s][i] = (v * (v + 1) / 2 - 1) % MOD;                // 2 + ... + v
            }
        }
        for (long long p = 2; p <= R; p++) {
            if (cnt[0][p] == cnt[0][p - 1]) continue;
            long long c = cnt[0][p - 1], s = sum[0][p - 1];
            auto drop = [&](int side, long long i, long long v) {       // v = the bound
                long long u = v / p;
                int t = u > R;
                long long j = t ? N / u : u;
                cnt[side][i] = (cnt[side][i] - cnt[t][j] + c + MOD) % MOD;
                sum[side][i] = (sum[side][i] - p * ((sum[t][j] - s + MOD) % MOD) % MOD
                                + MOD) % MOD;
            };
            for (long long k = 1; k <= min(R, N / (p * p)); k++) drop(1, k, N / k);
            for (long long v = R; v >= p * p; v--) drop(0, v, v);
            primes.push_back(p);
        }
        for (int s = 0; s < 2; s++)
            for (long long i = 1; i <= R; i++)
                F[s][i] = (A * sum[s][i] + B * cnt[s][i]) % MOD;
    }
    long long primeSum(long long x) const { return x <= R ? F[0][x] : F[1][N / x]; }

    // Sum of f(m) over 2 <= m <= x whose smallest prime is primes[i] or later.
    long long S(long long x, size_t i) const {
        long long below = i ? primes[i - 1] : 1;
        if (x <= below) return 0;
        long long res = primeSum(x) - primeSum(below) + MOD;            // m prime
        for (size_t j = i; j < primes.size() && primes[j] * primes[j] <= x; j++) {
            long long p = primes[j], q = p;                             // q = p^e
            for (int e = 1; q <= x / p; e++, q *= p)                    // p^(e+1) <= x
                res += value(p, e) * S(x / q, j + 1) % MOD + value(p, e + 1);
        }
        return res % MOD;
    }
    long long total() const { return (S(N, 0) + 1) % MOD; }             // + f(1)
};
