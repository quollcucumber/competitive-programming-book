#include "hash-tables/safe_hash.hpp"
#include "hash-tables/chained_map.hpp"
#include "hash-tables/open_map.hpp"
#include "hash-tables/set_hash.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937_64 rng(3);
    auto rnd = [&](int n) { return (int)(rng() % n); };
    for (int it = 0; it < 6000; it++) {
        int kinds = 1 + rnd(12);
        vector<uint64_t> keys(kinds);
        for (auto& k : keys) k = rnd(2) ? rng() : (uint64_t)(rnd(6) - 2);  // includes 0 and 2^64-1
        ChainedMap a;
        OpenMap b(kinds);  // tight: small tables wrap round often
        unordered_map<uint64_t, int, SafeHash> u;
        map<uint64_t, int> ra, rb;
        for (int q = 0; q < 80; q++) {
            uint64_t k = keys[rnd(kinds)];
            int v = rnd(1000);
            a[k] += v; ra[k] += v; u[k] += v;
            if (rnd(2)) { b[k] += v; rb[k] += v; } else { b.erase(k); rb.erase(k); }
            for (auto x : keys) {
                CHECK((a.find(x) != -1) == (bool)ra.count(x));
                if (ra.count(x)) CHECK(a[x] == ra[x] && u[x] == ra[x]);
                CHECK(b.contains(x) == (bool)rb.count(x));
                if (rb.count(x)) CHECK(b[x] == rb[x]);
            }
            CHECK(accumulate(b.used.begin(), b.used.end(), 0) == (int)rb.size());
        }
        int n = rnd(10), vals = 1 + rnd(4);
        vector<int> s(n);
        for (int& x : s) x = rnd(vals);
        MultisetCompare mc(s, vals);
        auto sub = [&](int l, int r) { vector<int> t(s.begin() + l, s.begin() + r); sort(t.begin(), t.end()); return t; };
        for (int q = 0; q < 30; q++) {
            int l1 = rnd(n + 1), r1 = l1 + rnd(n - l1 + 1), l2 = rnd(n + 1), r2 = l2 + rnd(n - l2 + 1);
            CHECK(mc.same(l1, r1, l2, r2) == (sub(l1, r1) == sub(l2, r2)));
        }
        long long even = 0;
        for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) {
            map<int, int> c;
            for (int i = l; i < r; i++) c[s[i]]++;
            bool ok = true;
            for (auto& p : c) ok &= p.second % 2 == 0;
            even += ok;
        }
        CHECK(even == countAllEven(s, vals));
    }
    const int N = 1000000;
    // keys that are multiples of a large power of two, and consecutive keys
    for (uint64_t step : {(uint64_t)1, (uint64_t)1 << 40, (uint64_t)107897}) {
        ChainedMap a;
        OpenMap b(N);
        for (int i = 0; i < N; i++) { a[i * step] = i; b[i * step] = i; }
        for (int i = 0; i < N; i++) CHECK(a[i * step] == i && b[i * step] == i);
        for (int i = 0; i < N; i += 2) b.erase(i * step);
        for (int i = 0; i < N; i++) CHECK(b.contains(i * step) == (i % 2 == 1));
    }
    vector<int> s(N);
    for (int& x : s) x = rnd(N);
    CHECK(countAllEven(s, N) >= 0);
    CHECK(countAllEven(vector<int>(N, 0), 1) == (long long)(N / 2) * (N / 2 + 1) / 2 + (long long)(N / 2) * (N / 2 - 1) / 2);
}
