#include "complexity/equal_pairs.hpp"
#include "complexity/loop_shapes.hpp"
#include "complexity/growing_array.hpp"
#include "complexity/binary_counter.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

double seconds(function<void()> f) {
    auto t = chrono::steady_clock::now();
    f();
    return chrono::duration<double>(chrono::steady_clock::now() - t).count();
}

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 10, range = 1 + rng() % 10;
        vector<int> a(n);
        for (auto& x : a) x = (int)(rng() % range) - 5;
        map<int, long long> cnt;
        long long want = 0;
        for (int x : a) want += cnt[x]++;
        CHECK(equalPairsSlow(a) == want);
        CHECK(equalPairsFast(a) == want);
    }
    CHECK(equalPairsFast({}) == 0 && equalPairsSlow({}) == 0);

    long long total = 0;
    for (long long n = 1; n <= 2000; n++) {
        CHECK(triangleLoop(n) == n * (n - 1) / 2);
        int lg = 0;
        while ((2LL << lg) <= n) lg++;
        CHECK(halvingLoop(n) == lg);
        long long r = 0;
        while ((r + 1) * (r + 1) <= n) r++;
        CHECK(squareRootLoop(n) == r);
        for (long long d = 1; d <= n; d++) total += n % d == 0;  // divisors of 1..n so far
        CHECK(multiplesLoop(n) == total);
        CHECK(total <= n * (log2((double)n) + 1) + 1e-6);
    }

    GrowingArray g;
    vector<int> v;
    for (int i = 0; i < 100000; i++) {
        int x = rng();
        g.push(x);
        v.push_back(x);
        CHECK(g.copies < 2LL * (long long)g.size && g.size == v.size());
        if (i < 300) for (int j = 0; j <= i; j++) CHECK(g.data[j] == v[j]);
    }
    for (size_t j = 0; j < v.size(); j++) CHECK(g.data[j] == v[j]);

    vector<int> bit(20, 0);
    long long flips = 0;
    for (int x = 1; x < (1 << 20); x++) {
        flips += increment(bit);
        CHECK(flips < 2LL * x && flips == 2LL * x - __builtin_popcount(x));
        if (x < 5000 || x % 1009 == 0) for (int i = 0; i < 20; i++) CHECK(bit[i] == (x >> i & 1));
    }

    for (int n : {10000, 100000}) {
        vector<int> a(n);
        for (auto& x : a) x = rng() % 1000000000;
        long long s = 0, f = 0;
        double ts = seconds([&] { s = equalPairsSlow(a); });
        double tf = seconds([&] { f = equalPairsFast(a); });
        CHECK(s == f);
        printf("n=%d slow %.3fs fast %.4fs\n", n, ts, tf);
    }
    vector<int> big(2000000);
    for (auto& x : big) x = rng() % 1000000000;
    long long got = 0;
    double t = seconds([&] { got = equalPairsFast(big); });
    printf("n=2e6 fast %.3fs (%lld)\n", t, got);
    CHECK(t < 2);
    CHECK(equalPairsFast(vector<int>(2000000, 7)) == 2000000LL * 1999999 / 2);
    long long h = 0;
    t = seconds([&] { h = multiplesLoop(1000000); });
    printf("multiples n=1e6: %lld in %.3fs\n", h, t);
}
