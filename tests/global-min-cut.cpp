#include "global-min-cut/gomory_hu.hpp"
#include "global-min-cut/karger.hpp"
#include "global-min-cut/stoer_wagner.hpp"
#include "global-min-cut/undirected_flow.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int main() {
    mt19937_64 rng(2);
    for (int it = 0; it < 12000; it++) {
        int n = rng() % 7 + 2, m = rng() % 16, W = rng() % 2 ? 3 : 1000000000;
        vector<CutEdge> es;
        vector<vector<long long>> w(n, vector<long long>(n, 0));
        UndirectedFlow net(n);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n; long long c = rng() % W;
            if (u == v) continue;
            es.push_back({u, v, c}); w[u][v] += c; w[v][u] += c; net.addEdge(u, v, c);
        }
        vector<long long> val(1 << n, 0);
        for (int S = 0; S < 1 << n; S++) for (auto& e : es) if ((S >> e.u ^ S >> e.v) & 1) val[S] += e.w;
        long long global = LLONG_MAX;
        vector<vector<long long>> lam(n, vector<long long>(n, LLONG_MAX));
        for (int S = 1; S + 1 < 1 << n; S++) {
            global = min(global, val[S]);
            for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
                if ((S >> i ^ S >> j) & 1) lam[i][j] = min(lam[i][j], val[S]);
        }
        auto [cut, side] = stoerWagner(w);
        int S = 0;
        for (int v : side) S |= 1 << v;
        CHECK(cut == global && S && S + 1 < 1 << n && val[S] == cut);
        long long k = LLONG_MAX;
        for (int r = 0; r < 150; r++) { long long x = kargerOnce(n, es, rng); CHECK(x >= global); k = min(k, x); }
        CHECK(k == global);
        auto tree = gomoryHu(n, net);
        // Every tree edge must really be a cut of that weight, and path minima must match.
        vector<vector<pair<int,long long>>> g(n);
        for (int v = 1; v < n; v++) g[v].push_back({tree.parent[v], tree.cut[v]}), g[tree.parent[v]].push_back({v, tree.cut[v]});
        for (int s = 0; s < n; s++) {
            vector<long long> d(n, -1); d[s] = LLONG_MAX; vector<int> q = {s};
            for (size_t i = 0; i < q.size(); i++) for (auto [u, c] : g[q[i]]) if (d[u] == -1) d[u] = min(d[q[i]], c), q.push_back(u);
            CHECK((int)q.size() == n);
            for (int t = 0; t < n; t++) if (t != s) CHECK(d[t] == lam[s][t]);
        }
        for (int v = 1; v < n; v++) {
            int A = 1 << v; vector<int> q = {v};
            for (size_t i = 0; i < q.size(); i++) for (auto [u, c] : g[q[i]])
                if (!(A >> u & 1) && !(q[i] == v && u == tree.parent[v])) A |= 1 << u, q.push_back(u);
            CHECK(val[A] == tree.cut[v]);
        }
    }
    int n = 500;
    vector<vector<long long>> w(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) w[i][j] = w[j][i] = rng() % 1000000;
    TIMED("stoer-wagner 500", 3, stoerWagner(w));
    int N = 500, M = 5000;
    UndirectedFlow net(N);
    for (int i = 0; i < M; i++) { int u = rng() % N, v = rng() % N; if (u != v) net.addEdge(u, v, rng() % 1000 + 1); }
    TIMED("gomory-hu 500/5000", 5, gomoryHu(N, net));
}
