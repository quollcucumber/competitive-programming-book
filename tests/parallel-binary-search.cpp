#include "parallel-binary-search/first_time.hpp"
#include "parallel-binary-search/kth_with_updates.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    {   // the example of the chapter
        vector<Add> a = {{1, 3}, {4, 2}, {0, 4}, {1, 1}, {3, 5}, {2, 2}, {4, 6}};
        vector<Goal> g = {{0, 1, 7}, {2, 4, 7}, {1, 3, 20}, {4, 4, 1}};
        CHECK((firstTimes(5, a, g) == vector<int>{3, 5, 8, 2}));
    }
    mt19937 rng(9);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 6 + 1, m = rng() % 9, q = rng() % 8;
        vector<Add> a(m);
        for (auto& x : a) x = {int(rng() % n), it % 40 ? int(rng() % 5) : 1000000000000000LL};
        vector<Goal> g(q);
        for (auto& x : g) {
            x = {int(rng() % n), int(rng() % n), it % 40 ? int(rng() % 15) : 2000000000000000LL};
            if (x.l > x.r) swap(x.l, x.r);
        }
        auto r = firstTimes(n, a, g);
        for (int i = 0; i < q; i++) {
            vector<long long> c(n, 0);
            int t = 0;
            while (t <= m && accumulate(c.begin() + g[i].l, c.begin() + g[i].r + 1, 0LL) < g[i].need) {
                if (t < m) c[a[t].pos] += a[t].amount;
                t++;
            }
            CHECK(r[i] == t);
        }
        vector<int> v(n);
        auto val = [&] { return it % 40 ? int(rng() % 6) - 3 : (rng() % 2 ? INT_MAX : INT_MIN); };
        for (int& x : v) x = val();
        RangeKth k(v);
        vector<int> want;
        for (int o = rng() % 15; o > 0; o--) {
            if (rng() % 2) {
                int i = rng() % n, x = val();
                k.assign(i, x);
                v[i] = x;
            } else {
                int l = rng() % n, r2 = rng() % n;
                if (l > r2) swap(l, r2);
                int kk = rng() % (r2 - l + 1) + 1;
                vector<int> s(v.begin() + l, v.begin() + r2 + 1);
                sort(s.begin(), s.end());
                want.push_back(s[kk - 1]);
                k.ask(l, r2, kk);
            }
        }
        CHECK(k.run() == want);
    }
    CHECK(RangeKth({}).run().empty());
    int n = 200000;
    vector<Add> a(n);
    vector<Goal> g(n);
    for (auto& x : a) x = {int(rng() % n), int(rng() % 1000)};
    for (auto& x : g) { x = {int(rng() % n), int(rng() % n), int(rng() % 50000000)}; if (x.l > x.r) swap(x.l, x.r); }
    auto now = [] { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); };
    double t = now();
    CHECK(firstTimes(n, a, g).size() == size_t(n));
    cerr << "first " << now() - t << "\n";
    n = 100000;
    vector<int> v(n);
    for (int& x : v) x = rng() % 1000000000;
    RangeKth k(v);
    for (int i = 0; i < n; i++) {
        int l = rng() % n, r = rng() % n;
        if (l > r) swap(l, r);
        if (i % 2) k.assign(l, rng() % 1000000000);
        else k.ask(l, r, rng() % (r - l + 1) + 1);
    }
    t = now();
    CHECK(k.run().size() == size_t(n / 2));
    cerr << "kth " << now() - t << "\n";
}
