#include "knapsack/zero_one.hpp"
#include "knapsack/unbounded.hpp"
#include "knapsack/bounded_binary.hpp"
#include "knapsack/bounded_queue.hpp"
#include "knapsack/subset_bitset.hpp"
#include "knapsack/subset_sqrt.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

// Try every number of copies of every item.
void brute(const vector<int>& w, const vector<ll>& v, const vector<int>& cp, int i, int left, ll val, ll& best) {
    if (i == (int)w.size()) { best = max(best, val); return; }
    for (int k = 0; k <= cp[i] && k * w[i] <= left; k++) brute(w, v, cp, i + 1, left - k * w[i], val + k * v[i], best);
}
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 5, C = rng() % 16;
        vector<int> w(n), cp(n), one(n, 1), inf(n, 100);
        vector<ll> v(n);
        for (int i = 0; i < n; i++) w[i] = rng() % 7 + 1, v[i] = rng() % 12, cp[i] = rng() % 6;
        auto b = knapsackBundles(w, v, cp, C), q = knapsackQueue(w, v, cp, C), u = knapsackUnbounded(w, v, C);
        auto w0 = w;
        if (n && it % 3 == 0) w0[rng() % n] = 0;
        auto z = knapsack01(w0, v, C);
        for (int c = 0; c <= C; c++) {
            ll x = 0, y = 0, t = 0;
            brute(w, v, cp, 0, c, 0, x); brute(w0, v, one, 0, c, 0, y); brute(w, v, inf, 0, c, 0, t);
            CHECK(b[c] == x && q[c] == x && z[c] == y && u[c] == t);
        }
        auto items = knapsack01Items(w0, v, C);
        ll sw = 0, sv = 0;
        for (int k = 0; k < (int)items.size(); k++) { CHECK(!k || items[k - 1] < items[k]); sw += w0[items[k]]; sv += v[items[k]]; }
        CHECK(sw <= C && sv == z[C]);
    }
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 11;
        vector<int> w(n);
        for (int& x : w) x = rng() % (it % 2 ? 3 : 10) + 1;
        set<int> s;
        for (int m = 0; m < 1 << n; m++) { int t = 0; for (int i = 0; i < n; i++) if (m >> i & 1) t += w[i]; s.insert(t); }
        auto a = subsetSums<30>(w); auto b = subsetSumsSmallTotal<100>(w);
        for (int t = 0; t <= 100; t++) { if (t <= 30) CHECK(a[t] == (bool)s.count(t)); CHECK(b[t] == (bool)s.count(t)); }
    }
    // the numbers printed in the chapter
    CHECK(knapsack01({3, 4, 5, 2}, {5, 6, 8, 3}, 9)[9] == 14);
    CHECK(knapsackUnbounded({3, 4, 5, 2}, {5, 6, 8, 3}, 9)[9] == 15);
    // near contest limits; the two bounded versions are compared with each other
    auto big = [&](int n, int C, int maxW, int maxC) {
        vector<int> w(n), cp(n); vector<ll> v(n);
        for (int i = 0; i < n; i++) w[i] = rng() % maxW + 1, cp[i] = rng() % maxC, v[i] = rng() % 1000000000;
        CHECK(knapsackBundles(w, v, cp, C) == knapsackQueue(w, v, cp, C));
    };
    big(200, 100000, 50, 1000000000); big(1000, 20000, 20000, 5); big(50, 100000, 100000, 1000);
    vector<int> w(5000); vector<ll> v(5000);
    for (int i = 0; i < 5000; i++) w[i] = rng() % 10000, v[i] = rng() % 1000000000;
    auto z = knapsack01(w, v, 20000); ll s = 0; for (int i : knapsack01Items(w, v, 20000)) s += v[i];
    CHECK(s == z[20000]);
    for (int kind = 0; kind < 3; kind++) {
        vector<int> a; int left = 200000;
        for (int x = 1; left > 0; x++) { int y = min(left, kind == 0 ? 1 : kind == 1 ? x : (int)(rng() % 1000 + 1)); a.push_back(y); left -= y; }
        auto r = subsetSumsSmallTotal<200000>(a);
        if (kind == 0) CHECK(r.count() == 200001);
        if (kind == 1) CHECK(r == subsetSums<200000>(a));
        CHECK(r[200000]);
    }
}
