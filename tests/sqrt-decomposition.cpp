#include "sqrt-decomposition/block_sum.hpp"
#include "sqrt-decomposition/block_count.hpp"
#include "sqrt-decomposition/nearest_lamp.hpp"
#include "sqrt-decomposition/neighbour_sum.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 30;
        vector<ll> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5;
        vector<ll> b = a;
        BlockSum s(a); BlockCount c(a, 1 + rng() % 7);
        for (int k = 0; k < 30; k++) {
            int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            ll x = (int)(rng() % 11) - 5;
            for (int i = l; i < r; i++) b[i] += x;
            s.update(l, r, x); c.update(l, r, x);
            l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            x = (int)(rng() % 41) - 20; ll sum = 0; int cnt = 0;
            for (int i = l; i < r; i++) sum += b[i], cnt += b[i] < x;
            CHECK(s.query(l, r) == sum); CHECK(c.countLess(l, r, x) == cnt);
        }
        int h = 1 + rng() % 6, w = 1 + rng() % 6; NearestLamp nl(h, w); vector<pair<int, int>> lamps;
        for (int k = 0; k < 40; k++) {
            int r = rng() % h, q = rng() % w;
            if (rng() % 2) { nl.addLamp(r, q); lamps.push_back({r, q}); }
            else { int best = INT_MAX; for (auto [x, y] : lamps) best = min(best, abs(x - r) + abs(y - q)); CHECK(nl.query(r, q) == best); }
        }
        n = 1 + rng() % 12; vector<vector<int>> g(n); int m = 0, p = rng() % 100;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if ((int)(rng() % 100) < p || (j == 0 && rng() % 2)) g[i].push_back(j), g[j].push_back(i), m++;
        NeighbourSum ns(g, m); vector<ll> val(n);
        for (int k = 0; k < 30; k++) {
            int v = rng() % n; ll x = (int)(rng() % 11) - 5; val[v] += x; ns.add(v, x);
            v = rng() % n; ll t = 0; for (int u : g[v]) t += val[u];
            CHECK(ns.query(v) == t);
        }
    }
    double t0 = now(); int n = 200000; ll sink = 0;
    BlockSum s(vector<ll>(n, 1)); BlockCount c(vector<ll>(n, 1), 1500);
    for (int i = 0; i < n; i++) { s.update(1, n - 1, 1); sink += s.query(1, n - 1); }
    cerr << "sum " << now() - t0 << "\n"; double t1 = now();
    for (int i = 0; i < 20000; i++) { c.update(1, n - 1, rng() % 5); sink += c.countLess(1, n - 1, rng() % 50000); }
    cerr << "count " << now() - t1 << "\n"; t1 = now();
    NearestLamp nl(400, 500);
    for (int i = 0; i < 100000; i++) { nl.addLamp(rng() % 400, rng() % 500); sink += nl.query(rng() % 400, rng() % 500); }
    cerr << "lamps " << now() - t1 << "\n"; t1 = now();
    int k = 630; vector<vector<int>> g(k); int m = 0;
    for (int i = 0; i < k; i++) for (int j = 0; j < i; j++) g[i].push_back(j), g[j].push_back(i), m++;
    NeighbourSum ns(g, m);
    for (int i = 0; i < 200000; i++) { ns.add(rng() % k, 1); sink += ns.query(rng() % k); }
    cerr << "graph " << now() - t1 << " " << sink << "\n"; CHECK(now() - t0 < 15);
}
