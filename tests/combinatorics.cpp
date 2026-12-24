#include "combinatorics/binomial.hpp"
#include "combinatorics/lucas.hpp"
#include "combinatorics/ballot.hpp"
#include "combinatorics/partitions.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    // Pascal's triangle against both binomial structures
    const int N = 300;
    Binomial B(2000000);
    vector<vector<long long>> P(N + 1, vector<long long>(N + 1, 0));
    for (int n = 0; n <= N; n++) {
        P[n][0] = 1;
        for (int k = 1; k <= n; k++) P[n][k] = (P[n - 1][k - 1] + P[n - 1][k]) % MOD;
        for (int k = -2; k <= n + 3; k++)
            CHECK(B.choose(n, k) == (k < 0 || k > n ? 0 : P[n][k]));
    }
    CHECK(Binomial(0).choose(0, 0) == 1);
    for (int p : {2, 3, 5, 7, 13, 101}) {
        LucasBinomial L(p);
        vector<vector<int>> Q(N + 1, vector<int>(N + 1, 0));
        for (int n = 0; n <= N; n++) {
            Q[n][0] = 1 % p;
            for (int k = 1; k <= n; k++) Q[n][k] = (Q[n - 1][k - 1] + Q[n - 1][k]) % p;
            for (int k = -1; k <= n + 2; k++)
                CHECK(L.choose(n, k) == (k < 0 || k > n ? 0 : Q[n][k]));
        }
    }
    LucasBinomial big(999983);
    long long direct = 1;  // C(999982*999983 + 5, 3) by the definition
    __int128 n = (__int128)999982 * 999983 + 5;
    direct = (long long)(n * (n - 1) / 2 * (n - 2) / 3 % 999983);
    CHECK(big.choose((long long)n, 3) == direct);
    CHECK(big.choose(1000000000000000000LL, 0) == 1);

    // Ballot numbers and Catalan numbers by enumerating all sequences
    for (int len = 0; len <= 14; len++)
        for (int start = 0; start <= 4; start++) {
            vector<long long> good(len + 1, 0);
            for (int mask = 0; mask < (1 << len); mask++) {
                int h = start;
                bool ok = true;
                for (int i = 0; i < len; i++) ok &= (h += (mask >> i & 1) ? 1 : -1) >= 0;
                if (ok) good[__builtin_popcount(mask)]++;
            }
            for (int up = 0; up <= len; up++)
                CHECK(staysNonNegative(B, start, up, len - up) == good[up]);
        }
    vector<long long> cat(400, 0);
    cat[0] = 1;
    for (int i = 1; i < 400; i++)
        for (int j = 0; j < i; j++) cat[i] = (cat[i] + cat[j] * cat[i - 1 - j]) % MOD;
    for (int i = 0; i < 400; i++) CHECK(catalan(B, i) == cat[i]);
    CHECK(catalan(B, 1000000) > 0);

    // Stirling numbers and derangements by listing permutations and set partitions
    auto S = stirlingSecond(3000), c = stirlingFirst(3000);
    auto D = derangements(1000000);
    for (int m = 0; m <= 8; m++) {
        vector<int> p(m);
        iota(p.begin(), p.end(), 0);
        vector<long long> byCycles(m + 1, 0);
        long long noFixed = 0;
        do {
            int cycles = 0;
            bool fixed = false;
            vector<bool> used(m, false);
            for (int i = 0; i < m; i++) {
                fixed |= p[i] == i;
                if (!used[i]) cycles++;
                for (int x = i; !used[x]; x = p[x]) used[x] = true;
            }
            byCycles[cycles]++;
            noFixed += !fixed;
        } while (next_permutation(p.begin(), p.end()));
        CHECK(D[m] == noFixed);
        vector<long long> byGroups(m + 1, 0);
        function<void(int, int)> split = [&](int i, int groups) {
            if (i == m) { byGroups[groups]++; return; }
            for (int g = 0; g <= groups; g++) split(i + 1, max(groups, g + 1));
        };
        split(0, 0);
        for (int k = 0; k <= m; k++) CHECK(c[m][k] == byCycles[k] && S[m][k] == byGroups[k]);
    }
    // the closed formula for S(n, k) given in the text
    for (int m = 0; m <= 60; m++)
        for (int k = 0; k <= m; k++) {
            long long sum = 0;
            for (int j = 0; j <= k; j++) {
                long long t = B.choose(k, j) * power(k - j, m) % MOD;
                sum += j % 2 ? MOD - t : t;
            }
            CHECK(sum % MOD * B.inv[k] % MOD == S[m][k]);
        }
}
