#include "lca/binary_lifting.hpp"
#include "lca/path_max.hpp"
#include "lca/euler_lca.hpp"
#include "lca/path_add.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
typedef vector<vector<int>> Graph;
mt19937_64 rng(20261224);
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); }

// kind 0: random parents, 1: path, 2: star, 3: long and thin, 4: caterpillar, 5: binary
Graph randomTree(int n, int kind, vector<array<int, 2>>* edges = nullptr) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), rng);
    Graph g(n);
    vector<array<int, 2>> e;
    for (int i = 1; i < n; i++) {
        int p = kind == 1 ? i - 1 : kind == 2 ? 0 : kind == 3 ? rnd(max(0, i - 3), i - 1)
              : kind == 4 ? (i % 2 ? max(0, i - 2) : i - 1) : kind == 5 ? (i - 1) / 2 : rnd(0, i - 1);
        e.push_back({name[i], name[p]});
    }
    shuffle(e.begin(), e.end(), rng);
    for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
    if (edges) *edges = e;
    return g;
}

// All pairs distances and the next step nxt[u][v] from u towards v, by BFS from everywhere.
struct Slow {
    int n; Graph d, nxt;
    Slow(const Graph& g) : n(g.size()), d(n, vector<int>(n, -1)), nxt(n, vector<int>(n, -1)) {
        for (int s = 0; s < n; s++) {
            vector<int> q{s};
            d[s][s] = 0, nxt[s][s] = s;
            for (int i = 0; i < (int)q.size(); i++) for (int w : g[q[i]]) if (d[s][w] < 0)
                d[s][w] = d[s][q[i]] + 1, nxt[w][s] = q[i], q.push_back(w);
        }
    }
    vector<int> path(int u, int v) const {
        vector<int> p{u};
        while (u != v) p.push_back(u = nxt[u][v]);
        return p;
    }
    bool above(int root, int a, int v) const { return d[root][a] + d[a][v] == d[root][v]; }
    int lca(int root, int u, int v) const {
        for (int x : path(u, root)) if (above(root, x, v)) return x;
        return -1;
    }
    vector<int> subtree(int root, int v) const {
        vector<int> s;
        for (int x = 0; x < n; x++) if (above(root, v, x)) s.push_back(x);
        return s;
    }
};
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    for (int it = 0; it < 12000; it++) {
        int n = rnd(1, 13), root = rnd(0, n - 1);
        vector<array<int, 2>> e;
        Graph g = randomTree(n, it % 6, &e);
        Slow s(g);
        Lifting t(g, root);
        DfsLca f(g, root);
        vector<vector<pair<int, ll>>> wg(n);
        map<pair<int, int>, ll> w;
        for (auto [a, b] : e) {
            ll x = rnd(-5, 5);
            wg[a].push_back({b, x}), wg[b].push_back({a, x});
            w[{a, b}] = w[{b, a}] = x;
        }
        PathMax pm(wg, root);
        for (int u = 0; u < n; u++) {
            auto up = s.path(u, root);
            for (int k = 0; k <= n + 1; k++)
                CHECK(t.ancestor(u, k) == (k < (int)up.size() ? up[k] : -1));
            for (int v = 0; v < n; v++) {
                int l = s.lca(root, u, v);
                CHECK(t.lca(u, v) == l && f.lca(u, v) == l && t.dist(u, v) == s.d[u][v]);
                auto p = s.path(u, v);
                for (int k = 0; k <= n; k++)
                    CHECK(t.onPath(u, v, k) == (k < (int)p.size() ? p[k] : -1));
                ll best = PathMax::NONE;
                for (int i = 0; i + 1 < (int)p.size(); i++) best = max(best, w[{p[i], p[i + 1]}]);
                CHECK(pm.query(u, v) == best);
            }
        }
        vector<PathAdd> adds;
        vector<ll> vert(n, 0), edge(n, 0);
        for (int q = rnd(0, 6); q--;) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            ll x = rnd(-9, 9);
            adds.push_back({u, v, x});
            auto p = s.path(u, v);
            for (int y : p) vert[y] += x;
            for (int i = 0; i + 1 < (int)p.size(); i++)
                edge[s.nxt[p[i]][root] == p[i + 1] ? p[i] : p[i + 1]] += x;
        }
        CHECK(addOnVertices(t, adds) == vert);
        auto got = addOnEdges(t, adds);
        got[root] = 0;
        CHECK(got == edge);
    }
    for (int kind = 0; kind < 6; kind++) {
        int n = 200000;
        Graph g = randomTree(n, kind);
        vector<vector<pair<int, ll>>> wg(n);
        for (int v = 0; v < n; v++) for (int x : g[v]) wg[v].push_back({x, (ll)v * x % 1000003});
        double t0 = now();
        Lifting t(g, 0);
        DfsLca f(g, 0);
        PathMax pm(wg, 0);
        vector<PathAdd> adds;
        ll sum = 0;
        for (int q = 0; q < 200000; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            CHECK(t.lca(u, v) == f.lca(u, v));
            sum += pm.query(u, v) + t.onPath(u, v, 0);
            adds.push_back({u, v, 1000000000});
        }
        auto a = addOnVertices(t, adds), b = addOnEdges(t, adds);
        CHECK(sum != 1 && *max_element(a.begin(), a.end()) >= 0 && b.size() == a.size());
        cerr << "big kind " << kind << ": " << now() - t0 << " s\n";
        CHECK(now() - t0 < 4);
    }
}
