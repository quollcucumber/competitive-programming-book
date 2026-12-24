#include "max-flow/ford_fulkerson.hpp"
#include "max-flow/dinic.hpp"
#include "max-flow/push_relabel.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

struct E3 { int u, v; ll c; };
ll cutValue(const vector<E3>& es, int mask) {
    ll c = 0;
    for (auto& e : es) if ((mask >> e.u & 1) && !(mask >> e.v & 1)) c += e.c;
    return c;
}
void compareAll(int n, const vector<E3>& es, int s, int t) {
    ScalingFlow a(n); Dinic b(n); PushRelabel c(n);
    for (auto& e : es) { a.addEdge(e.u, e.v, e.c); b.addEdge(e.u, e.v, e.c); c.addEdge(e.u, e.v, e.c); }
    ll x = a.maxFlow(s, t), y = b.maxFlow(s, t), z = c.maxFlow(s, t);
    CHECK(x == y && y == z);
}
int main() {
    mt19937_64 rng(1);
    for (int it = 0; it < 40000; it++) {
        int n = 2 + rng() % 6, m = rng() % 15;
        ll top = it % 3 == 0 ? 1 : it % 3 == 1 ? 6 : 1000000000000LL;
        vector<E3> es(m);
        for (auto& e : es) e = {(int)(rng() % n), (int)(rng() % n), (ll)(rng() % (top + 1))};
        int s = rng() % n, t = rng() % n;
        if (s == t) continue;
        ll best = LLONG_MAX;
        for (int mask = 0; mask < 1 << n; mask++)
            if ((mask >> s & 1) && !(mask >> t & 1)) best = min(best, cutValue(es, mask));
        ScalingFlow a(n); Dinic b(n); PushRelabel c(n);
        for (auto& e : es) { a.addEdge(e.u, e.v, e.c); b.addEdge(e.u, e.v, e.c); c.addEdge(e.u, e.v, e.c); }
        CHECK(a.maxFlow(s, t) == best);
        CHECK(b.maxFlow(s, t) == best);
        CHECK(c.maxFlow(s, t) == best);
        // the flow is legal and the reported cut is minimum
        vector<ll> net(n, 0);
        for (int i = 0; i < m; i++) {
            ll f = b.flowOn(2 * i);
            CHECK(0 <= f && f <= es[i].c);
            net[es[i].u] -= f; net[es[i].v] += f;
        }
        for (int v = 0; v < n; v++) CHECK(net[v] == (v == s ? -best : v == t ? best : 0));
        int mask = 0;
        for (int v = 0; v < n; v++) if (b.onSourceSide(v)) mask |= 1 << v;
        CHECK((mask >> s & 1) && !(mask >> t & 1) && cutValue(es, mask) == best);
        // undirected
        Dinic d(n);
        for (auto& e : es) d.addEdge(e.u, e.v, e.c, e.c);
        ll ub = LLONG_MAX;
        for (int k = 0; k < 1 << n; k++)
            if ((k >> s & 1) && !(k >> t & 1)) ub = min(ub, cutValue(es, k) + cutValue(es, ((1 << n) - 1) ^ k));
        CHECK(d.maxFlow(s, t) == ub);
    }
    for (int it = 0; it < 30; it++) {
        int n = 50 + rng() % 100, m = rng() % 2000;
        vector<E3> es(m);
        for (auto& e : es) e = {(int)(rng() % n), (int)(rng() % n), (ll)(rng() % 1000)};
        compareAll(n, es, 0, n - 1);
    }
    {   // unit capacities: 100000 + 100000 vertices, 500000 edges
        int L = 100000; Dinic d(2 * L + 2);
        for (int i = 0; i < L; i++) { d.addEdge(2 * L, i, 1); d.addEdge(L + i, 2 * L + 1, 1); }
        for (int i = 0; i < 5 * L; i++) d.addEdge(rng() % L, L + rng() % L, 1);
        CHECK(d.maxFlow(2 * L, 2 * L + 1) > 0);
    }
    {   // layered graph and a random graph near usual limits
        int layers = 50, w = 40, n = layers * w + 2;
        vector<E3> es;
        for (int i = 0; i < w; i++) { es.push_back({n - 2, i, 1000000000}); es.push_back({(layers - 1) * w + i, n - 1, 1000000000}); }
        for (int l = 0; l + 1 < layers; l++) for (int i = 0; i < w; i++) for (int k = 0; k < 10; k++)
            es.push_back({l * w + i, (l + 1) * w + (int)(rng() % w), (ll)(rng() % 1000000000)});
        compareAll(n, es, n - 2, n - 1);
    }
}
