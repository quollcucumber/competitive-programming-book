#include "lazy-propagation/range_add_sum.hpp"
#include "lazy-propagation/lazy_segtree.hpp"
#include "lazy-propagation/affine_sum.hpp"
#include "lazy-propagation/add_min_count.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 20;
        vector<ll> a(n, 0), b(n), c(n);
        for (auto& x : b) x = (int)(rng() % 7) - 3;
        for (auto& x : c) x = (int)(rng() % 7) - 3;
        vector<AffineSum::S> sb(n); vector<AddMinCount::S> sc(n);
        for (int i = 0; i < n; i++) sb[i] = {b[i], 1}, sc[i] = {c[i], 1};
        AddSumTree t(n); LazySegTree<AffineSum> u(sb); LazySegTree<AddMinCount> w(sc);
        for (int k = 0; k < 40; k++) {
            int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            ll x = (int)(rng() % 7) - 3; int type = rng() % 3;
            t.add(l, r, x); w.update(l, r, x);
            // the general map uses k = -1, 0, 1 so that values stay small
            AffineSum::F f = type == 0 ? AffineSum::add(x) : type == 1 ? AffineSum::assign(x) : AffineSum::F{-1, x};
            u.update(l, r, f);
            for (int i = l; i < r; i++) a[i] += x, c[i] += x, b[i] = type == 0 ? b[i] + x : type == 1 ? x : x - b[i];
            l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            CHECK(t.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            auto q = u.query(l, r);
            CHECK(q.sum == accumulate(b.begin() + l, b.begin() + r, 0LL) && q.len == r - l);
            auto z = w.query(l, r);
            CHECK(z.cnt == (l < r ? count(c.begin() + l, c.begin() + r, *min_element(c.begin() + l, c.begin() + r)) : 0));
            if (l < r) CHECK(z.mn == *min_element(c.begin() + l, c.begin() + r));
        }
    }
    double t0 = now();
    int n = 500000; AddSumTree t(n); LazySegTree<AffineSum> u(vector<AffineSum::S>(n, {0, 1}));
    for (int i = 0; i < 500000; i++) {
        int l = rng() % n, r = rng() % n + 1; if (l > r) swap(l, r);
        ll x = rng() % 1000000; t.add(l, r, x); u.update(l, r, AffineSum::add(x));
        l = rng() % n, r = rng() % n + 1; if (l > r) swap(l, r);
        CHECK(t.sum(l, r) == u.query(l, r).sum);
    }
    cerr << "big: " << now() - t0 << " s\n"; CHECK(now() - t0 < 8);
}
