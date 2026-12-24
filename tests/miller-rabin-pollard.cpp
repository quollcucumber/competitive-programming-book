#include "miller-rabin-pollard/miller_rabin.hpp"
#include "miller-rabin-pollard/rho_floyd.hpp"
#include "miller-rabin-pollard/rho_brent.hpp"
#include "miller-rabin-pollard/factorize.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    const int N = 1000000;
    vector<int> spf(N + 1, 0);
    for (int i = 2; i <= N; i++) if (!spf[i]) for (int j = i; j <= N; j += i) if (!spf[j]) spf[j] = i;
    CHECK(!isPrime(0) && !isPrime(1));
    for (int i = 2; i <= N; i++) {
        CHECK(isPrime(i) == (spf[i] == i));
        if (spf[i] != i && (i < 100000 || i % 7 == 0)) {
            ull d = rhoBrent(i), e = rhoFloyd(i);
            CHECK(d > 1 && d < (ull)i && i % d == 0);
            CHECK(e > 1 && e < (ull)i && i % e == 0);
        }
        vector<ull> f;
        for (int x = i; x > 1; x /= spf[x]) f.push_back(spf[x]);
        if (i < 200000) CHECK(factorize(i) == f);
    }
    CHECK(factorize(1).empty());

    mt19937_64 rng(5);
    for (int it = 0; it < 3000; it++) {
        ull a = rng(), b = rng(), m = rng() | 1, s = 0;
        a %= m; b %= m;
        ull x = a;
        for (ull e = b; e; e >>= 1) {                 // addition only
            if (e & 1) s = (unsigned __int128)s + x >= m ? s - (m - x) : s + x;
            x = x >= m - x ? x - (m - x) : x + x;
        }
        CHECK(mulMod(a, b, m) == s);
    }
    // random windows near several sizes, compared with division by all small primes
    vector<ull> ps;
    for (int i = 2; i <= N; i++) if (spf[i] == i) ps.push_back(i);
    for (ull base : {4000000000ULL, 999999000000ULL}) for (ull n = base; n < base + 600; n++) {
        bool p = true;
        for (ull q : ps) { if (q * q > n) break; if (n % q == 0) { p = false; break; } }
        CHECK(isPrime(n) == p);
    }
    // strong pseudoprimes to the bases 2; 2,3; 2,3,5; ... and Carmichael numbers
    for (ull n : {2047ULL, 1373653ULL, 25326001ULL, 3215031751ULL, 2152302898747ULL,
                  3474749660383ULL, 341550071728321ULL, 3825123056546413051ULL, 561ULL, 41041ULL,
                  825265ULL, 321197185ULL, 18446744073709551615ULL})
        CHECK(!isPrime(n));
    CHECK(isPrime(18446744073709551557ULL) && isPrime(1000000007) && isPrime(999999999999999989ULL));
    CHECK(rhoBrent(4294967291ULL * 4294967291ULL) == 4294967291ULL);

    auto randomPrime = [&](ull hi) { ull p; do p = rng() % hi + 2; while (!isPrime(p)); return p; };
    for (int it = 0; it < 100; it++) {                // hard case: two primes near 1e9
        vector<ull> f = {randomPrime(1000000000), randomPrime(1000000000)};
        sort(f.begin(), f.end());
        CHECK(factorize(f[0] * f[1]) == f);
    }
    for (int it = 0; it < 300; it++) {
        ull n = rng() >> (rng() % 60);
        if (!n) continue;
        ull prod = 1;
        for (ull p : factorize(n)) { CHECK(isPrime(p)); prod *= p; }
        CHECK(prod == n);
    }
    ull a = 4294967291ULL, b = 4294967279ULL;
    CHECK(factorize(a * b) == vector<ull>({b, a}));
}
