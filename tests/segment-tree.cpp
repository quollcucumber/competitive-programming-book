#include "segment-tree/recursive.hpp"
#include "segment-tree/segtree.hpp"
#include "segment-tree/max_subarray.hpp"
#include "segment-tree/affine.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 20;
        vector<ll> a(n);
        vector<MaxSubarray::T> ms(n);
        vector<Affine::T> af(n);
        auto rnd = [&] { return (ll)(int)(rng() % 21) - 10; };
        auto raf = [&] { return Affine::T{(ll)(rng() % Affine::P), (ll)(rng() % Affine::P)}; };
        for (int i = 0; i < n; i++) a[i] = rnd(), ms[i] = MaxSubarray::leaf(a[i]), af[i] = raf();
        SumTree s(a); SegTree<MaxSubarray> m(ms); SegTree<Affine> f(af);
        for (int k = 0; k < 30; k++) {
            if (n) {
                int p = rng() % n;
                a[p] = rnd(); s.set(p, a[p]); m.set(p, MaxSubarray::leaf(a[p]));
                af[p] = raf(); f.set(p, af[p]);
                CHECK(f.get(p).k == af[p].k);
            }
            int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            ll tot = 0, best = 0, pre = 0, suf = 0;
            for (int i = l; i < r; i++) {
                ll c = 0;
                for (int j = i; j < r; j++) { c += a[j]; best = max(best, c); if (i == l) pre = max(pre, c); }
                suf = max(suf, c); tot += a[i];
            }
            CHECK(s.sum(l, r) == tot);
            auto q = m.query(l, r);
            CHECK(q.sum == tot && q.best == best && q.pre == pre && q.suf == suf);
            ll x = rng() % Affine::P, y = x;
            for (int i = l; i < r; i++) y = (af[i].k * y + af[i].b) % Affine::P;
            auto g = f.query(l, r);
            CHECK((g.k * x + g.b) % Affine::P == y);
        }
    }
    double t0 = now();
    int n = 500000; vector<ll> a(n, 1000000000); vector<MaxSubarray::T> ms(n, MaxSubarray::leaf(1000000000));
    SumTree s(a); SegTree<MaxSubarray> m(ms);
    for (int i = 0; i < 500000; i++) {
        int p = rng() % n, l = rng() % n, r = rng() % n + 1; ll x = (int)(rng() % 2000000001) - 1000000000;
        s.set(p, x); m.set(p, MaxSubarray::leaf(x)); if (l > r) swap(l, r);
        CHECK(s.sum(l, r) == m.query(l, r).sum);
    }
    cerr << "big: " << now() - t0 << " s\n"; CHECK(now() - t0 < 8);
}
