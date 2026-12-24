#include "mst/kruskal.hpp"
#include "mst/prim_heap.hpp"
#include "mst/prim_dense.hpp"
#include "mst/boruvka.hpp"
#include "mst/second_best.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using Adj = vector<vector<pair<int, long long>>>;

long long weightOf(int n, const vector<Edge>& e, const vector<int>& ids) {
    Groups g(n);
    long long s = 0;
    for (int i : ids) { CHECK(g.unite(e[i].u, e[i].v)); s += e[i].w; }
    return s;
}
Adj toAdj(int n, const vector<Edge>& e) {
    Adj a(n);
    for (auto [u, v, w] : e) { a[u].push_back({v, w}); a[v].push_back({u, w}); }
    return a;
}

int main() {
    mt19937 rng(5);
    CHECK(kruskal(0, {}).empty() && boruvka(0, {}).empty() && primHeap({}).first == 0);
    CHECK(primDense(0, [](int, int) { return 0LL; }).empty() && !secondBest(0, {}, false));
    for (int it = 0; it < 60000; it++) {
        int n = 1 + rng() % 6, m = rng() % 11;
        long long R = 1 + rng() % 8;
        vector<Edge> e(m);
        for (auto& x : e) {
            x = {(int)(rng() % n), (int)(rng() % n), (long long)(rng() % R) - (long long)(rng() % 3)};
            if (it % 5 == 0) x.w *= 1000000000000LL;
        }
        Groups comp(n);
        int parts = n;
        for (auto& x : e) parts -= comp.unite(x.u, x.v);
        // every acyclic edge set with one tree per component
        vector<pair<long long, int>> all;
        for (int s = 0; s < (1 << m); s++) if (__builtin_popcount(s) == n - parts) {
            Groups g(n);
            long long w = 0;
            bool ok = true;
            for (int i = 0; i < m && ok; i++) if (s >> i & 1) { ok = g.unite(e[i].u, e[i].v); w += e[i].w; }
            if (ok) all.push_back({w, s});
        }
        sort(all.begin(), all.end());
        auto k = kruskal(n, e), b = boruvka(n, e);
        CHECK((int)k.size() == n - parts && (int)b.size() == n - parts);
        CHECK(weightOf(n, e, k) == all[0].first && weightOf(n, e, b) == all[0].first);
        // each weight occurs equally often in every MST
        auto ws = [&](int s) { multiset<long long> r; for (int i = 0; i < m; i++) if (s >> i & 1) r.insert(e[i].w); return r; };
        for (auto [w, s] : all) if (w == all[0].first) CHECK(ws(s) == ws(all[0].second));
        auto plain = secondBest(n, e, false), strict = secondBest(n, e, true);
        if (parts > 1) { CHECK(!plain && !strict); continue; }
        auto [pw, par] = primHeap(toAdj(n, e));
        CHECK(pw == all[0].first && par[0] == -1);
        for (int v = 1; v < n; v++) CHECK(par[v] >= 0);
        CHECK(plain.has_value() == (all.size() > 1));
        if (plain) CHECK(*plain == all[1].first);
        size_t j = 0;
        while (j < all.size() && all[j].first == all[0].first) j++;
        CHECK(strict.has_value() == (j < all.size()));
        if (strict) CHECK(*strict == all[j].first);
    }
    for (int it = 0; it < 5000; it++) {  // complete graphs
        int n = 1 + rng() % 9;
        vector<vector<long long>> c(n, vector<long long>(n, 0));
        vector<Edge> e;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) {
            c[i][j] = c[j][i] = (long long)(rng() % 12) - 3;
            e.push_back({i, j, c[i][j]});
        }
        auto par = primDense(n, [&](int u, int v) { return c[u][v]; });
        Groups g(n);
        long long w = 0;
        CHECK(par[0] == -1);
        for (int v = 1; v < n; v++) { CHECK(g.unite(v, par[v])); w += c[v][par[v]]; }
        CHECK(w == weightOf(n, e, kruskal(n, e)));
    }
    // the graph of the chapter
    vector<Edge> e = {{1, 2, 1}, {4, 5, 2}, {1, 3, 3}, {0, 2, 4}, {0, 1, 5}, {2, 3, 6}, {3, 4, 7}, {3, 5, 8}, {2, 4, 9}};
    CHECK((kruskal(6, e) == vector<int>{0, 1, 2, 3, 6}));
    CHECK((primHeap(toAdj(6, e)) == pair<long long, vector<int>>{17, {-1, 2, 0, 1, 3, 4}}));
    CHECK(*secondBest(6, e, false) == 18 && *secondBest(6, e, true) == 18);
    vector<Edge> tie = {{0, 1, 2}, {1, 2, 5}, {0, 2, 5}};
    CHECK(*secondBest(3, tie, false) == 7 && *secondBest(3, tie, true) == 10);

    auto timed = [](const char* name, double limit, auto f) {
        auto t0 = chrono::steady_clock::now();
        auto r = f();
        double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cout << name << " " << s << " s\n";
        CHECK(s < limit);
        return r;
    };
    int n = 200000;
    for (int shape = 0; shape < 2; shape++) {  // long path plus random edges, then random
        vector<Edge> big;
        for (int i = 1; i < n; i++)
            big.push_back({shape ? (int)(rng() % i) : i - 1, i, 1 + (long long)(rng() % (shape ? 1000000000 : 10))});
        while (big.size() < 500000) big.push_back({(int)(rng() % n), (int)(rng() % n), 1 + (long long)(rng() % 1000000000)});
        auto k = timed("kruskal", 2, [&] { return kruskal(n, big); });
        auto b = timed("boruvka", 2, [&] { return boruvka(n, big); });
        auto a = toAdj(n, big);
        auto p = timed("prim heap", 2, [&] { return primHeap(a); });
        long long w = weightOf(n, big, k);
        CHECK(weightOf(n, big, b) == w && p.first == w);
        auto s = timed("second best", 3, [&] { return secondBest(n, big, true); });
        CHECK(s && *s > w);
    }
    int N = 5000;
    vector<array<long long, 2>> pts(N);
    for (auto& p : pts) p = {(long long)(rng() % 1000000), (long long)(rng() % 1000000)};
    auto cost = [&](int u, int v) { return abs(pts[u][0] - pts[v][0]) + abs(pts[u][1] - pts[v][1]); };
    auto par = timed("prim dense", 2, [&] { return primDense(N, cost); });
    long long w = 0;
    vector<Edge> full;
    for (int v = 1; v < N; v++) w += cost(v, par[v]);
    for (int i = 0; i < N; i++) for (int j = 0; j < i; j++) full.push_back({i, j, cost(i, j)});
    CHECK(weightOf(N, full, kruskal(N, full)) == w);
}
