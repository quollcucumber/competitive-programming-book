#include "link-cut-tree/lct.hpp"
#include "link-cut-tree/spanning_forest.hpp"
#include "link-cut-tree/subtree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
typedef unsigned long long ull;
mt19937 rng(11);

struct Affine {
    using T = pair<ull, ull>;
    T operator()(const T& f, const T& g) const { return {f.first * g.first, f.second * g.first + g.second}; }
};

struct Brute {
    int n; vector<set<int>> adj;
    Brute(int n) : n(n), adj(n + 1) {}
    vector<int> parents(int r) {
        vector<int> p(n + 1, -1), st = {r}; p[r] = 0;
        while (!st.empty()) { int x = st.back(); st.pop_back(); for (int y : adj[x]) if (p[y] < 0) p[y] = x, st.push_back(y); }
        return p;
    }
    vector<int> path(int u, int v) {
        auto p = parents(u); vector<int> r;
        if (p[v] < 0) return r;
        for (int x = v; x; x = p[x]) r.push_back(x);
        std::reverse(r.begin(), r.end());
        return r;
    }
};

void randomForests() {
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % 9;
        LinkCut<pair<ull, ull>, Affine> t(n, {1, 0});
        SubtreeLinkCut s(n);
        Brute b(n);
        vector<pair<ull, ull>> val(n + 1, {1, 0});
        vector<ll> num(n + 1, 0);
        for (int q = 0; q < 60; q++) {
            int u = 1 + rng() % n, v = 1 + rng() % n, k = rng() % 8;
            auto p = b.path(u, v);
            CHECK(t.connected(u, v) == !p.empty());
            if (k <= 2) {
                bool ok = t.link(u, v);
                CHECK(ok == p.empty());
                if (ok) s.link(u, v), b.adj[u].insert(v), b.adj[v].insert(u);
            } else if (k == 3) {
                bool ok = t.cut(u, v);
                CHECK(ok == (bool)b.adj[u].count(v));
                if (ok) s.cut(u, v), b.adj[u].erase(v), b.adj[v].erase(u);
            } else if (k == 4) {
                val[v] = {rng(), rng()}; t.set(v, val[v]);
                ll x = (int)(rng() % 21) - 10; num[v] += x; s.add(v, x);
            } else if (k == 5 && !p.empty()) {
                pair<ull, ull> r = {1, 0};
                for (int x : p) r = Affine()(r, val[x]);
                CHECK(t.path(u, v) == r);
            } else if (k == 6 && !p.empty()) {
                auto par = b.parents(u);
                vector<int> comp;
                for (int i = 1; i <= n; i++) if (par[i] >= 0) comp.push_back(i);
                int w = comp[rng() % comp.size()];
                set<int> anc;
                for (int x = v; x; x = par[x]) anc.insert(x);
                int l = w; while (!anc.count(l)) l = par[l];
                CHECK(t.lca(v, w, u) == l);
                ll sum = 0, all = 0;
                for (int i : comp) { all += num[i]; int x = i; while (x && x != v) x = par[x]; if (x) sum += num[i]; }
                CHECK(s.subtree(v, u) == sum);
                CHECK(s.tree(v) == all);
            }
        }
    }
}

void randomSpanning() {
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 8, m = rng() % 20, W = 1 + rng() % 10;
        GrowingSpanningForest g(n, m);
        vector<array<int, 3>> e;
        for (int i = 0; i < m; i++) {
            int u = 1 + rng() % n, v = 1 + rng() % n, w = (int)(rng() % W) - 3;
            g.addEdge(u, v, w); e.push_back({w, u, v});
            auto f = e; sort(f.begin(), f.end());
            vector<int> c(n + 1); iota(c.begin(), c.end(), 0);
            ll sum = 0;
            for (auto [w2, a, b] : f) if (c[a] != c[b]) { int x = c[a], y = c[b]; for (int& z : c) if (z == x) z = y; sum += w2; }
            CHECK(sum == g.total);
        }
    }
}

int main() {
    randomForests();
    randomSpanning();
    for (int kind = 0; kind < 3; kind++) {
        auto t0 = chrono::steady_clock::now();
        int n = 200000;
        LinkCut<pair<ull, ull>, Affine> t(n, {1, 0});
        SubtreeLinkCut s(n);
        vector<int> par(n + 1);
        for (int i = 2; i <= n; i++) {
            par[i] = kind == 0 ? i - 1 : kind == 1 ? i / 2 : 1 + rng() % (i - 1);
            CHECK(t.link(i, par[i])); s.link(i, par[i]);
        }
        ull h = 0;
        for (int q = 0; q < 200000; q++) {
            int i = 2 + rng() % (n - 1), u = 1 + rng() % n, v = 1 + rng() % n;
            t.set(u, {rng(), rng()}); s.add(u, 1);
            h += t.path(u, v).second;
            if (q % 2) { CHECK(t.cut(i, par[i])); s.cut(i, par[i]); CHECK(t.link(i, par[i])); s.link(i, par[i]); }
            else CHECK(s.tree(v) == q + 1);
        }
        double x = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << "kind " << kind << " " << x << " " << (h & 1) << "\n";
        CHECK(x < 8);
    }
    GrowingSpanningForest g(100000, 200000);
    for (int i = 0; i < 200000; i++) g.addEdge(1 + rng() % 100000, 1 + rng() % 100000, rng());
}
