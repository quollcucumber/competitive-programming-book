#include "fenwick-tree/fenwick.hpp"
#include "fenwick-tree/kth.hpp"
#include "fenwick-tree/range_fenwick.hpp"
#include "fenwick-tree/prefix_max.hpp"
#include "fenwick-tree/fenwick2d.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 20;
        vector<ll> a(n), b(n), c(n, 0), m(n, LLONG_MIN);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        for (auto& x : b) x = rng() % 4;
        Fenwick f(a), g(b), empty(n);
        for (int i = 0; i < n; i++) empty.add(i, a[i]);
        CHECK(empty.t == f.t);
        RangeFenwick rf(n);
        FenwickMax fm(n);
        for (int s = 0; s < 30; s++) {
            if (n) {
                int p = rng() % n; ll x = (int)(rng() % 21) - 10;
                a[p] += x; f.add(p, x);
                p = rng() % n; int y = rng() % 4;
                g.add(p, y - b[p]); b[p] = y;
                p = rng() % n; m[p] = max(m[p], x); fm.raise(p, x);
            }
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            ll x = (int)(rng() % 21) - 10;
            for (int i = l; i < r; i++) c[i] += x;
            rf.add(l, r, x);
            l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            CHECK(f.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            CHECK(rf.sum(l, r) == accumulate(c.begin() + l, c.begin() + r, 0LL));
            for (int i = 0; i < n; i++) CHECK(rf.get(i) == c[i]);
            ll mx = LLONG_MIN;
            for (int i = 0; i < r; i++) mx = max(mx, m[i]);
            CHECK(fm.prefixMax(r) == mx);
            ll k = 1 + rng() % 40, s2 = 0; int p = 0;
            while (p < n && s2 + b[p] < k) s2 += b[p++];
            CHECK(fenwickKth(g, k) == p);
        }
    }
    for (int it = 0; it < 1000; it++) {
        int h = rng() % 8, w = rng() % 8;
        vector<vector<ll>> a(h, vector<ll>(w, 0));
        Fenwick2D f(h, w);
        for (int s = 0; s < 30; s++) {
            if (h && w) { int i = rng() % h, j = rng() % w; ll x = (int)(rng() % 21) - 10; a[i][j] += x; f.add(i, j, x); }
            int r1 = rng() % (h + 1), r2 = rng() % (h + 1), c1 = rng() % (w + 1), c2 = rng() % (w + 1);
            if (r1 > r2) swap(r1, r2);
            if (c1 > c2) swap(c1, c2);
            ll t = 0;
            for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) t += a[i][j];
            CHECK(f.sum(r1, c1, r2, c2) == t);
        }
    }
    double t0 = now();
    int n = 1000000; ll all = 0, chk = 0;
    Fenwick f(n); RangeFenwick rf(n); FenwickMax fm(n);
    for (int i = 0; i < n; i++) {
        int x = rng() % 1000000000; all += x; f.add(rng() % n, x);
        int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
        rf.add(l, r, 1000); chk += 1000LL * (r - l); fm.raise(l, x);
    }
    CHECK(f.prefix(n) == all); CHECK(rf.sum(0, n) == chk);
    for (int i = 0; i < 1000000; i++) {
        ll k = 1 + rng() % all; int p = fenwickKth(f, k);
        CHECK(f.prefix(p) < k && f.prefix(p + 1) >= k);
    }
    Fenwick2D g(1000, 1000); all = 0;
    for (int i = 0; i < 200000; i++) { int x = rng() % 1000; all += x; g.add(rng() % 1000, rng() % 1000, x); }
    CHECK(g.prefix(1000, 1000) == all);
    cerr << "big: " << now() - t0 << " s\n"; CHECK(now() - t0 < 8);
}
