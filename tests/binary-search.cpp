#include "binary-search/first_true.hpp"
#include "binary-search/count_equal.hpp"
#include "binary-search/split_groups.hpp"
#include "binary-search/kth_pair_sum.hpp"
#include "binary-search/best_average.hpp"
#include "binary-search/ternary_real.hpp"
#include "binary-search/valley.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(1);
int rnd(int a, int b) { return a + (int)(rng() % (b - a + 1)); }

int main() {
    for (int it = 0; it < 20000; it++) {
        // first true, with the ends never evaluated
        long long lo = rnd(-20, 20), hi = lo + rnd(1, 30), ans = rnd(lo + 1, hi);
        CHECK(firstTrue(lo, hi, [&](long long x) { CHECK(x > lo && x < hi); return x >= ans; }) == ans);

        int n = rnd(0, 9);
        vector<int> a(n);
        for (auto& x : a) x = rnd(-4, 4);
        sort(a.begin(), a.end());
        for (int x = -5; x <= 5; x++) CHECK(countEqual(a, x) == count(a.begin(), a.end(), x));

        n = rnd(1, 9);
        a.assign(n, 0);
        for (auto& x : a) x = rnd(0, it % 3 ? 9 : 1);
        int k = rnd(1, 10);
        long long best = LLONG_MAX;
        for (int mask = 0; mask < 1 << (n - 1); mask++) {
            if (__builtin_popcount(mask) >= k) continue;
            long long big = 0, s = 0;
            for (int i = 0; i < n; i++) {
                s += a[i];
                big = max(big, s);
                if (mask >> i & 1) s = 0;
            }
            best = min(best, big);
        }
        CHECK(smallestLargestSum(a, k) == best);

        vector<int> b(rnd(1, 7));
        for (auto& x : a) x = rnd(-9, 9);
        for (auto& x : b) x = rnd(-9, 9);
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        vector<long long> sums;
        for (int x : a) for (int y : b) sums.push_back(x + y);
        sort(sums.begin(), sums.end());
        for (size_t i = 0; i < sums.size(); i++) CHECK(kthPairSum(a, b, i + 1) == sums[i]);

        if (it % 5 == 0) {
            shuffle(a.begin(), a.end(), rng);
            k = rnd(1, n);
            double av = -1e9;
            for (int l = 0; l < n; l++) for (int r = l + k; r <= n; r++)
                av = max(av, accumulate(a.begin() + l, a.begin() + r, 0) / double(r - l));
            CHECK(fabs(bestAverage(a, k) - av) < 1e-9);
        }

        // valleys with a flat bottom
        int len = rnd(1, 12), from = rnd(0, len - 1), to = rnd(from, len - 1);
        vector<int> f(len, 0);
        for (int i = from - 1; i >= 0; i--) f[i] = f[i + 1] + rnd(1, 5);
        for (int i = to + 1; i < len; i++) f[i] = f[i - 1] + rnd(1, 5);
        CHECK(valleyMin(0, len - 1, [&](long long i) { return f.at(i); }) == from);

        double c = rnd(-100, 100) / 7.0, w = rnd(1, 9);
        double got = ternaryMin(-10, 10, [&](double x) { return w * fabs(x - c); });
        CHECK(fabs(got - max(-10.0, min(10.0, c))) < 1e-9);
        got = ternaryMin(-10, 10, [&](double x) { return (x - c) * (x - c); });
        CHECK(fabs(got - max(-10.0, min(10.0, c))) < 1e-5);
    }
    // the examples from the chapter
    vector<int> s = {1, 3, 3, 5, 8, 8, 8, 12};
    vector<int> asked;
    CHECK(firstTrue(-1, 8, [&](int i) { asked.push_back(i); return s[i] >= 8; }) == 4);
    CHECK(asked == (vector<int>{3, 5, 4}));
    CHECK(countEqual(s, 8) == 3);
    CHECK(smallestLargestSum({4, 2, 7, 1, 5, 3}, 3) == 8);
    CHECK(canSplit({4, 2, 7, 1, 5, 3}, 2, 14) && canSplit({4, 2, 7, 1, 5, 3}, 3, 10));
    CHECK(!canSplit({4, 2, 7, 1, 5, 3}, 3, 7) && canSplit({4, 2, 7, 1, 5, 3}, 4, 7));
    CHECK(kthPairSum({1, 4, 6}, {2, 3, 9}, 5) == 8);
    CHECK(fabs(bestAverage({2, 6, 1, 5, 4}, 2) - 4.5) < 1e-9);
    auto walk = [](double x) { return hypot(x, 3) + hypot(4 - x, 1); };
    CHECK(fabs(ternaryMin(0, 6, walk) - 3) < 1e-6 && fabs(walk(3) - 4 * sqrt(2)) < 1e-12);
    for (double x : {2., 4., 4 / 3., 8 / 3.}) cerr << "walk " << x << " " << walk(x) << "\n";
    vector<int> v = {9, 6, 4, 4, 4, 5, 8};
    CHECK(valleyMin(0, 6, [&](int i) { return v[i]; }) == 2);

    auto t0 = chrono::steady_clock::now();
    CHECK(firstTrue(-4000000000000000000LL, 4000000000000000000LL, [](long long x) { return x >= 77; }) == 77);
    int n = 200000;
    vector<int> a(n), b(n);
    for (auto& x : a) x = rnd(0, 1000000000);
    for (auto& x : b) x = rnd(-1000000000, 1000000000);
    long long r = smallestLargestSum(a, 1000);
    CHECK(canSplit(a, 1000, r) && !canSplit(a, 1000, r - 1));
    CHECK(bestAverage(a, 1000) > 5e8);
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    CHECK(kthPairSum(a, b, 1) == a[0] + b[0]);
    CHECK(kthPairSum(a, b, (long long)n * n) == (long long)a[n - 1] + b[n - 1]);
    kthPairSum(a, b, (long long)n * n / 2);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cerr << sec << "s\n";
    CHECK(sec < 5);
}
