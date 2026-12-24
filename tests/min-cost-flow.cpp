#include "min-cost-flow/mcmf.hpp"
#include "min-cost-flow/convex.hpp"
#include "min-cost-flow/circulation.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(1);
    int plain = 0;
    for (int it = 0; it < 12000; it++) {
        int n = 2 + rng() % 4, m = rng() % 7;
        vector<CostEdge> es(m);
        for (auto& e : es) e = {(int)(rng() % n), (int)(rng() % n), (ll)(rng() % 3), (ll)(rng() % 14) - 4};
        int s = 0, t = n - 1;
        map<ll, ll> cheapest;                 // net flow s -> t to least cost
        vector<ll> f(m, 0);
        while (true) {
            vector<ll> net(n, 0); ll c = 0;
            for (int i = 0; i < m; i++) { net[es[i].u] -= f[i]; net[es[i].v] += f[i]; c += f[i] * es[i].cost; }
            bool ok = true;
            for (int v = 0; v < n; v++) if (v != s && v != t && net[v]) ok = false;
            if (ok) { auto [p, fresh] = cheapest.insert({net[t], c}); if (!fresh) p->second = min(p->second, c); }
            int i = 0;
            while (i < m && f[i] == es[i].cap) f[i++] = 0;
            if (i == m) break;
            f[i]++;
        }
        auto [cc, cf] = minCostCirculation(n, es);
        CHECK(cc == cheapest[0]);
        vector<ll> net(n, 0); ll c = 0;
        for (int i = 0; i < m; i++) { CHECK(0 <= cf[i] && cf[i] <= es[i].cap); net[es[i].u] -= cf[i]; net[es[i].v] += cf[i]; c += cf[i] * es[i].cost; }
        CHECK(c == cc && count(net.begin(), net.end(), 0) == n);
        if (cc < 0) continue;                 // there is a negative cycle
        plain++;
        auto fresh = [&]() { MinCostFlow g(n); for (auto& e : es) g.addEdge(e.u, e.v, e.cap, e.cost); return g; };
        for (ll want = 0; want <= 5; want++) {
            auto g = fresh();
            auto [fl, co] = g.solve(s, t, want);
            CHECK(fl == min(want, cheapest.rbegin()->first) && co == cheapest[fl]);
            vector<ll> nt(n, 0);
            for (int i = 0; i < m; i++) { nt[es[i].u] -= g.flowOn(2 * i); nt[es[i].v] += g.flowOn(2 * i); }
            for (int v = 1; v + 1 < n; v++) CHECK(nt[v] == 0);
            CHECK(nt[t] == fl);
        }
        ll least = LLONG_MAX;
        for (auto [fl, co] : cheapest) if (fl >= 0) least = min(least, co);
        auto g = fresh();
        CHECK(g.solve(s, t, MinCostFlow::INF, true).second == least);
    }
    CHECK(plain > 3000);
    for (int it = 0; it < 5000; it++) {       // share k units among parallel convex roads
        int r = 1 + rng() % 4, k = rng() % 6;
        MinCostFlow g(2);
        vector<ll> best(k + 1, 1e9); best[0] = 0;
        for (int i = 0; i < r; i++) {
            int len = 1 + rng() % 4; vector<ll> f = {0}, d(len);
            for (auto& x : d) x = (int)(rng() % 15) - 4;
            sort(d.begin(), d.end());
            for (ll x : d) f.push_back(f.back() + x);
            addConvexEdge(g, 0, 1, f);
            for (int j = k; j >= 0; j--) for (int x = 1; x <= min(j, len); x++) best[j] = min(best[j], best[j - x] + f[x]);
        }
        auto [fl, co] = g.solve(0, 1, k);
        if (best[k] < 1e8) CHECK(fl == k && co == best[k]); else CHECK(fl < k);
    }
    {   // 300 x 300 assignment: 602 vertices, 90600 edges
        int n = 300; MinCostFlow g(2 * n + 2);
        for (int i = 0; i < n; i++) { g.addEdge(2 * n, i, 1, 0); g.addEdge(n + i, 2 * n + 1, 1, 0); for (int j = 0; j < n; j++) g.addEdge(i, n + j, 1, rng() % 1000000000); }
        CHECK(g.solve(2 * n, 2 * n + 1).first == n);
        MinCostFlow h(500);
        for (int i = 0; i < 10000; i++) h.addEdge(rng() % 500, rng() % 500, rng() % 100, rng() % 1000000);
        CHECK(h.solve(0, 499).first > 0);
    }
}
