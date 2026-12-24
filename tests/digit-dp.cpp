#include "digit-dp/digit_sum_count.hpp"
#include "digit-dp/zero_count.hpp"
#include "digit-dp/digit_sum_total.hpp"
#include "digit-dp/digit_sum_queries.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int digitSum(long long x) { int s = 0; for (; x; x /= 10) s += x % 10; return s; }
int zeros(long long x) { int z = 0; for (; x; x /= 10) z += x % 10 == 0; return z; }

int main() {
    const long long MOD = DigitSumTotal::MOD, TOP = 1000000000000000000LL;
    mt19937_64 rng(12);
    DigitSumCount a; ZeroCount b; DigitSumTotal c;
    auto q = make_unique<DigitSumQueries>();

    // every N up to 12000 against running counts
    vector<long long> cnt(60), sum(60), zer(10);
    vector<vector<long long>> seen(60);
    for (int N = 0; N <= 12000; N++) {
        int s = digitSum(N);
        cnt[s]++, sum[s] += N, seen[s].push_back(N);
        if (N) zer[zeros(N)]++;
        for (int t : {0, s, int(rng() % 45), 59}) {
            CHECK(a.count(N, t) == cnt[t]);
            CHECK(c.total(to_string(N), t) == sum[t] % MOD);
            CHECK(q->countBelow(N + 1, t) == cnt[t]);
        }
        for (int z = 0; z < 7; z++) CHECK(b.count(N, z) == zer[z]);
    }
    for (int s = 0; s < 60; s++)
        for (size_t k = 0; k < seen[s].size(); k++) CHECK(q->kth(k + 1, s) == seen[s][k]);

    // windows [L, R] anywhere up to 10^18 against direct enumeration
    for (int it = 0; it < 3000; it++) {
        long long R = it == 0 ? TOP : rng() % TOP;
        if (it % 3 == 1) { long long p = 1; for (int e = rng() % 19; e--;) p *= 10; R = min(TOP, p + (long long)(rng() % 500)); }
        long long L = max(1LL, R - (long long)(rng() % 1000));
        int s = max(0, digitSum(R) - int(rng() % 12)), z = rng() % 19;
        if (it % 3 == 1) s = rng() % 20;
        long long n1 = 0, n2 = 0, t = 0;
        for (long long x = L; x <= R; x++) {
            if (digitSum(x) == s) n1++, t = (t + x) % MOD;
            n2 += zeros(x) == z;
        }
        CHECK(a.count(R, s) - a.count(L - 1, s) == n1);
        CHECK(b.count(R, z) - b.count(L - 1, z) == n2);
        CHECK((c.total(to_string(R), s) - c.total(to_string(L - 1), s) + MOD) % MOD == t);
        if (R < TOP && s <= 162) CHECK(q->countBelow(R + 1, s) - q->countBelow(L, s) == n1);
    }

    // extremes, and k-th against countBelow
    long long all = 0;
    for (int s = 0; s <= 162; s++) {
        long long w = q->countBelow(TOP, s);
        all += w;
        CHECK(w == a.count(TOP - 1, s) && q->kth(w + 1, s) == -1);
        for (int it = 0; it < 200; it++) {
            long long k = it == 0 ? 1 : it == 1 ? w : (long long)(rng() % w) + 1, x = q->kth(k, s);
            CHECK(digitSum(x) == s && q->countBelow(x, s) == k - 1);
        }
    }
    CHECK(all == TOP && q->kth(1, 162) == TOP - 1);

    // worked examples of the chapter
    CHECK(a.count(327, 5) == 18 && b.count(105, 1) == 14 && c.total("299", 5) - c.total("199", 5) == 866);
    CHECK(q->kth(17, 5) == 311);

    // big: 10^6 queries, N of 60 digits (all sums together give N(N+1)/2), N of 1000 digits
    long long x = 0;
    for (int it = 0; it < 1000000; it++) x ^= q->countBelow(rng() % TOP, rng() % 163);
    if (x == 42) puts("");
    string N = "7"; while (N.size() < 60) N += char('0' + rng() % 10);
    long long v = 0, got = 0;
    for (char ch : N) v = (v * 10 + ch - '0') % MOD;
    for (int s = 0; s <= 540; s++) got += c.total(N, s);
    CHECK(got % MOD == v * ((v + 1) % MOD) % MOD * ((MOD + 1) / 2) % MOD);
    string big = "9"; while (big.size() < 1000) big += char('0' + rng() % 10);
    c.total(big, 4500);
}
