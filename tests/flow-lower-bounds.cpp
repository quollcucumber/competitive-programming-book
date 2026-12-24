#include "flow-lower-bounds/bounded_flow.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(1);
    int good = 0;
    for (int it = 0; it < 30000; it++) {
        int n = 2 + rng() % 4, m = rng() % 8;
        struct E4 { int u, v; ll lo, hi; };
        vector<E4> es(m);
        for (auto& e : es) { ll a = rng() % 3, b = rng() % 3; if (rng() % 2) a = 0; e = {(int)(rng() % n), (int)(rng() % n), min(a, b), max(a, b)}; }
        int s = rng() % n, t = (s + 1 + rng() % (n - 1)) % n;
        bool circ = false, any = false; ll lo = LLONG_MAX, hi = LLONG_MIN;
        vector<ll> f(m);
        for (int i = 0; i < m; i++) f[i] = es[i].lo;
        while (true) {
            vector<ll> net(n, 0);
            for (int i = 0; i < m; i++) { net[es[i].u] += f[i]; net[es[i].v] -= f[i]; }
            bool ok = true;
            for (int v = 0; v < n; v++) if (v != s && v != t && net[v]) ok = false;
            if (ok) { any = true; lo = min(lo, net[s]); hi = max(hi, net[s]); circ |= net[s] == 0; }
            int i = 0;
            while (i < m && f[i] == es[i].hi) { f[i] = es[i].lo; i++; }
            if (i == m) break;
            f[i]++;
        }
        auto fresh = [&]() { BoundedFlow g(n); for (auto& e : es) g.addEdge(e.u, e.v, e.lo, e.hi); return g; };
        auto legal = [&](BoundedFlow& g, ll value) {
            vector<ll> net(n, 0);
            for (int i = 0; i < m; i++) { ll x = g.flowOn(i); CHECK(es[i].lo <= x && x <= es[i].hi); net[es[i].u] += x; net[es[i].v] -= x; }
            for (int v = 0; v < n; v++) CHECK(net[v] == (v == s ? value : v == t ? -value : 0));
        };
        auto a = fresh(), b = fresh(), c = fresh(), d = fresh();
        bool r = a.circulation();
        CHECK(r == circ);
        if (r) legal(a, 0);
        // Hoffman: feasible exactly when lo(out of X) <= hi(into X) for all X
        bool hoff = true;
        for (int x = 0; x < 1 << n; x++) { ll o = 0, in = 0; for (auto& e : es) { bool p = x >> e.u & 1, q = x >> e.v & 1; if (p && !q) o += e.lo; if (!p && q) in += e.hi; } hoff &= o <= in; }
        CHECK(hoff == circ);
        // the feasible value has to be non-negative because t -> s only carries >= 0
        bool nonneg = any && hi >= 0;
        auto x = b.feasible(s, t), y = c.maxFlow(s, t), z = d.minFlow(s, t);
        CHECK(!!x == nonneg && !!y == nonneg && !!z == nonneg);
        if (nonneg) { good++; legal(b, *x); CHECK(*y == hi && *z == lo); legal(c, hi); legal(d, lo); }
    }
    CHECK(good > 3000);
    {   int n = 5000; BoundedFlow g(n);
        for (int i = 0; i < 30000; i++) { int u = rng() % n, v = rng() % n; g.addEdge(u, v, 0, rng() % 1000000); }
        for (int i = 0; i < n; i++) g.addEdge(i, (i + 1) % n, rng() % 1000, 1000 + rng() % 1000000);
        CHECK(g.maxFlow(0, n - 1).has_value());
    }
}
