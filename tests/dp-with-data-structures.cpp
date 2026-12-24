#include "dp-with-data-structures/max_fenwick.hpp"
#include "dp-with-data-structures/increasing_weight.hpp"
#include "dp-with-data-structures/window_min.hpp"
#include "dp-with-data-structures/range_add_max.hpp"
#include "dp-with-data-structures/distinct_blocks.hpp"
#include "dp-with-data-structures/two_workers.hpp"
#include "dp-with-data-structures/catching.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int main() {
    mt19937 rng(3);
    auto pick = [&](int lo, int hi) { return lo + (int)(rng() % (hi - lo + 1)); };
    for (int it = 0; it < 6000; it++) {
        int n = pick(0, 9);
        vector<int> a(n);
        vector<long long> w(n), x(n), c(n + 1);
        for (auto& v : a) v = pick(-3, 4);
        for (auto& v : w) v = pick(-3, 9);
        for (auto& v : x) v = pick(-6, 6);
        for (auto& v : c) v = pick(-5, 9);
        long long inc = 0;
        for (int s = 0; s < 1 << n; s++) {
            long long sum = 0; int prev = -100; bool ok = true;
            for (int i = 0; i < n; i++) if (s >> i & 1) ok &= a[i] > prev, prev = a[i], sum += w[i];
            if (ok) inc = max(inc, sum);
        }
        CHECK(bestIncreasingWeight(a, w) == inc);

        int k = pick(1, 11);
        long long cross = 4e18;
        for (int s = 0; s < 1 << n; s++) {          // bit i: land on stone i + 1
            if (n && !(s >> (n - 1) & 1)) continue;
            long long sum = c[0]; int prev = 0; bool ok = true;
            for (int i = 0; i < n; i++) if (s >> i & 1) ok &= i + 1 - prev <= k, prev = i + 1, sum += c[i + 1];
            if (ok) cross = min(cross, sum);
        }
        CHECK(cheapestCrossing(c, k) == cross);

        vector<int> b(n);
        for (auto& v : b) v = pick(0, min(n - 1, 4));
        long long fee = pick(-1, 4), blocks = n ? -4e18 : 0;
        for (int s = 0; n && s < 1 << (n - 1); s++) {    // bit i: cut after element i
            long long sum = 0; set<int> now;
            for (int i = 0; i < n; i++) {
                now.insert(b[i]);
                if (i == n - 1 || (s >> i & 1)) sum += (long long)now.size() - fee, now.clear();
            }
            blocks = max(blocks, sum);
        }
        CHECK(bestBlocks(b, fee) == blocks);

        long long p = pick(-6, 6), q = pick(-6, 6), walk = 4e18;
        for (int s = 0; s < 1 << n; s++) {
            long long pos[2] = {p, q}, sum = 0;
            for (int i = 0; i < n; i++) sum += abs(pos[s >> i & 1] - x[i]), pos[s >> i & 1] = x[i];
            walk = min(walk, sum);
        }
        CHECK(twoWorkers(p, q, x) == walk);

        vector<Drop> d(n);
        for (auto& e : d) e = {pick(0, 6), pick(-4, 4), pick(-1, 6)};
        long long got = 0;
        for (int s = 0; s < 1 << n; s++) {
            bool ok = true; long long sum = 0;
            for (int i = 0; i < n; i++) if (s >> i & 1) {
                sum += d[i].value;
                for (int j = 0; j < i; j++) if (s >> j & 1)
                    ok &= abs(d[i].place - d[j].place) <= abs(d[i].time - d[j].time);
            }
            if (ok) got = max(got, sum);
        }
        CHECK(bestCatch(d) == got);

        RangeAddMax t(n + 1);
        vector<long long> plain(n + 1, 0);
        for (int o = 0; o < 10; o++) {
            int l = pick(0, n), r = pick(l + 1, n + 1), v = pick(-5, 5);
            t.add(l, r, v);
            for (int i = l; i < r; i++) plain[i] += v;
            l = pick(0, n), r = pick(l + 1, n + 1);
            CHECK(t.query(l, r) == *max_element(plain.begin() + l, plain.begin() + r));
        }
    }
    int n = 500000;
    vector<int> a(n), b(n);
    vector<long long> w(n), x(n);
    vector<Drop> d(n);
    for (int i = 0; i < n; i++) {
        a[i] = rng() % 1000000000, b[i] = rng() % 1000, w[i] = rng() % 1000000000, x[i] = rng() % 1000000000;
        d[i] = {(long long)(rng() % 1000000000), (long long)(rng() % 1000000000), 1000000000};
    }
    vector<int> up(n);
    iota(up.begin(), up.end(), 0);
    CHECK(bestIncreasingWeight(up, w) == accumulate(w.begin(), w.end(), 0LL));
    CHECK(bestIncreasingWeight(a, w) > 0);
    CHECK(cheapestCrossing(w, n) == w[0] + w[n - 1]);
    CHECK(bestBlocks(up, 1) == n - 1);
    CHECK(bestBlocks(b, 100) > 0);
    CHECK(twoWorkers(0, 1000000000, x) > 0);
    CHECK(bestCatch(d) > 0);
}
