#include "sublinear-sums/du_sieve.hpp"
#include "sublinear-sums/prime_count.hpp"
#include "sublinear-sums/min25.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    const int T = 3000;
    vector<long long> mu(T + 1), phi(T + 1), pi(T + 1), fsum(T + 1), tau(T + 1);
    auto val = [](long long p, int e) { return ((p % MOD) * 7 * e + (e == 1 ? 3 : 11 * e)) % MOD; };
    for (int m = 1; m <= T; m++) {
        int x = m;
        long long M = 1, F = 1, f = 1, t = 1;
        for (int p = 2; p <= x; p++) if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; F *= e == 1 ? p - 1 : p; }
            M = e == 1 ? -M : 0;
            f = f * val(p, e) % MOD;
            t *= e + 1;
        }
        bool prime = m > 1;
        for (int d = 2; d * d <= m; d++) prime &= m % d != 0;
        mu[m] = mu[m - 1] + M;
        phi[m] = phi[m - 1] + F;
        pi[m] = pi[m - 1] + prime;
        fsum[m] = (fsum[m - 1] + f) % MOD;
        tau[m] = tau[m - 1] + t;
    }
    for (int n = 1; n <= T; n++) {
        DuSieve d(n);
        PrimeCount c(n);
        for (int k = 1; k <= n; k++) {
            CHECK(d.sumMu(n / k) == mu[n / k] && d.sumPhi(n / k) == (unsigned long long)phi[n / k]);
            CHECK(c.count(n / k) == pi[n / k]);
        }
        CHECK(Min25(n, 7, 3, val).total() == fsum[n]);
        CHECK(Min25(n, 0, 2, [](long long, int e) { return e + 1LL; }).total() == tau[n] % MOD);
    }
    auto clock0 = chrono::steady_clock::now();
    auto lap = [&](const char* s) {
        auto t = chrono::steady_clock::now();
        cout << s << " " << chrono::duration<double>(t - clock0).count() << "\n";
        clock0 = t;
    };
    CHECK(PrimeCount(100000000000LL).count(100000000000LL) == 4118054813LL);
    lap("count 1e11");
    CHECK(DuSieve(1000000000).sumMu(1000000000) == -222);
    CHECK(DuSieve(1000000000).sumPhi(1000000000) == 303963551173008414ULL);
    lap("du 1e9 twice");
    DuSieve big(10000000000LL);
    CHECK(big.sumMu(10000000000LL) == -33722);
    lap("du 1e10");
    long long N = 10000000000LL;                      // phi two ways, modulo MOD and 2^64
    auto phiVal = [](long long p, int e) {
        long long r = p - 1;
        while (--e) r = r % MOD * p % MOD;
        return r % MOD;
    };
    long long viaMin = Min25(N, 1, MOD - 1, phiVal).total();
    lap("min25 1e10");
    long long want = 0, tri = 0;                      // sum of phi = sum mu(d) * T(N/d)
    (void)tri;
    for (long long l = 1, r; l <= N; l = r + 1) {
        long long q = N / l;
        r = N / q;
        long long m = ((big.sumMu(r) - (l > 1 ? big.sumMu(N / (N / (l - 1))) : 0)) % MOD + MOD) % MOD;
        want = (want + m * ((__int128)q * (q + 1) / 2 % MOD)) % MOD;
    }
    CHECK(viaMin == want);
}
