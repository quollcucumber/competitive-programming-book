#include "offline-dynamic-connectivity/bipartite.hpp"
#include "offline-dynamic-connectivity/expiry_forest.hpp"
#include "offline-dynamic-connectivity/rollback_dsu.hpp"
#include "offline-dynamic-connectivity/time_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int main() {
    mt19937 rng(5);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 7 + 1, T = rng() % 12, m = rng() % 12;
        vector<TimedEdge> es;
        for (int i = 0; i < m; i++) { int l = rng() % (T + 1), r = rng() % (T + 1); if (l > r) swap(l, r); es.push_back({l, r, int(rng() % n), int(rng() % n)}); }
        vector<vector<int>> comp(T, vector<int>(n)); vector<int> cnt(T, 0); vector<char> bip(T, 1);
        for (int t = 0; t < T; t++) {
            auto& c = comp[t]; iota(c.begin(), c.end(), 0);
            for (int k = 0; k < n; k++) for (auto& e : es) if (e.l <= t && t < e.r) c[e.u] = c[e.v] = min(c[e.u], c[e.v]);
            for (int v = 0; v < n; v++) cnt[t] += c[v] == v;
            bool any = false;
            for (int S = 0; S < 1 << n && !any; S++) { bool ok = true; for (auto& e : es) if (e.l <= t && t < e.r && !((S >> e.u ^ S >> e.v) & 1)) ok = false; any |= ok; }
            bip[t] = any;
        }
        TimeTree tree(T); RollbackDSU dsu(n); int calls = 0;
        for (auto& e : es) tree.addEdge(e.l, e.r, e.u, e.v);
        tree.run(dsu, [&](int t, RollbackDSU& d) {
            CHECK(t == calls++ && d.components == cnt[t]);
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) CHECK((d.find(a) == d.find(b)) == (comp[t][a] == comp[t][b]));
        });
        CHECK(calls == T && dsu.components == n);
        CHECK(OfflineBipartite(n, T, es).answer == bip);
        ExpiryForest f(n, m);
        for (int t = 0; t < T; t++) {
            for (int i = 0; i < m; i++) if (es[i].r == t) f.erase(i);
            for (int i = 0; i < m; i++) if (es[i].l == t && es[i].l < es[i].r) f.insert(i, es[i].u, es[i].v, es[i].r);
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) CHECK(f.connected(a, b) == (comp[t][a] == comp[t][b]));
        }
    }
    int n = 200000, T = 200000;
    vector<TimedEdge> es; vector<vector<int>> end(T + 1), start(T + 1);
    for (int i = 0; i < T; i++) { int r = min(T, i + 1 + int(rng() % T)); es.push_back({i, r, int(rng() % n), int(rng() % n)}); start[i].push_back(i); end[r].push_back(i); }
    vector<char> x(T), y(T);
    TIMED("time tree 2e5", 4, { TimeTree tree(T); RollbackDSU dsu(n); for (auto& e : es) tree.addEdge(e.l, e.r, e.u, e.v);
        tree.run(dsu, [&](int t, RollbackDSU& d) { x[t] = d.find(t) == d.find(0); }); });
    TIMED("bipartite 2e5", 4, OfflineBipartite(n, T, es));
    TIMED("expiry forest 2e5", 4, { ExpiryForest f(n, T); for (int t = 0; t < T; t++) { for (int i : end[t]) f.erase(i); for (int i : start[t]) f.insert(i, es[i].u, es[i].v, es[i].r); y[t] = f.connected(t, 0); } });
    CHECK(x == y);
}
