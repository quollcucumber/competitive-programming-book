#include "inclusion-exclusion/bounded_sum.hpp"
#include "inclusion-exclusion/exactly.hpp"
#include "inclusion-exclusion/union_dfs.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937_64 rng(2);
    Binomial B(2000000);
    for (int it = 0; it < 4000; it++) {
        int m = 1 + rng() % 5, total = rng() % 20;
        vector<int> cap(m);
        for (auto& x : cap) x = rng() % 7;
        vector<long long> ways(total + 1, 0);
        ways[0] = 1;
        for (int c : cap) {
            vector<long long> next(total + 1, 0);
            for (int s = 0; s <= total; s++)
                for (int x = 0; x <= c && s + x <= total; x++) next[s + x] += ways[s];
            ways = next;
        }
        CHECK(boundedSolutions(B, total, cap) == ways[total] % MOD);
    }
    CHECK(boundedSolutions(B, 1000000, vector<int>(20, 1000000)) == B.choose(1000019, 19));
    CHECK(boundedSolutions(B, 1000000, vector<int>(20, 50000)) == 1);

    for (int it = 0; it < 4000; it++) {
        int m = rng() % 7, objects = rng() % 30;
        vector<long long> chosen(m + 1, 0), exact(m + 1, 0);
        for (int o = 0; o < objects; o++) {
            int has = rng() % (1 << m);
            exact[__builtin_popcount(has)]++;
            for (int T = 0; T < (1 << m); T++)
                if ((T & has) == T) chosen[__builtin_popcount(T)]++;
        }
        CHECK(exactlyFromChosen(B, chosen) == exact);
    }
    {  // permutations of 4000 items by the number of fixed points: they add up to 4000!
        int m = 4000;
        vector<long long> chosen(m + 1);
        for (int j = 0; j <= m; j++) chosen[j] = B.choose(m, j) * B.fact[m - j] % MOD;
        auto exact = exactlyFromChosen(B, chosen);
        long long sum = 0;
        for (long long x : exact) sum += x;
        CHECK(sum % MOD == B.fact[m] && exact[m] == 1 && exact[m - 1] == 0);
    }
    for (int it = 0; it < 5000; it++) {
        int m = rng() % 6;
        long long limit = rng() % 200;
        vector<long long> d(m);
        for (auto& x : d) x = 1 + rng() % (it % 2 ? 12 : 60);
        long long count = 0;
        for (long long x = 1; x <= limit; x++) {
            bool hit = false;
            for (long long y : d) hit |= x % y == 0;
            count += hit;
        }
        CHECK(countMultiples(d, limit) == count);
    }
    vector<long long> primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71};
    long long big = countMultiples(primes, 1000000000000000000LL);
    double none = 1;
    for (long long p : primes) none *= 1 - 1.0 / p;
    CHECK(fabs(big / 1e18 - (1 - none)) < 1e-9);
    CHECK(countMultiples({1000000000000000000LL, 999999999999999999LL}, 1000000000000000000LL) == 2);
}
