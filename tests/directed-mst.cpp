#include "directed-mst/chu_liu.hpp"
#include "directed-mst/tarjan_dmst.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int main() {
    mt19937_64 rng(4);
    auto valid = [](int n, int root, const DirectedMST& g, const vector<int>& in, long long cost) {
        long long sum = 0;
        for (int v = 0; v < n; v++) if (v == root) CHECK(in[v] == -1); else {
            CHECK(in[v] != -1 && g.edges[in[v]].to == v); sum += g.edges[in[v]].w; }
        CHECK(sum == cost);
        vector<char> ok(n, 0); ok[root] = 1;
        for (int v = 0; v < n; v++) {
            vector<int> p; int x = v;
            while (!ok[x]) { p.push_back(x); CHECK((int)p.size() <= n); x = g.edges[in[x]].from; }
            for (int y : p) ok[y] = 1;
        }
    };
    for (int it = 0; it < 60000; it++) {
        int n = rng() % 6 + 1, m = rng() % 13, root = rng() % n, W = rng() % 3 ? 5 : 1000000000;
        vector<Arc> arcs; DirectedMST g(n);
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n; long long w = (long long)(rng() % (2 * W)) - W;
            arcs.push_back({u, v, w}); g.addEdge(u, v, w);
        }
        long long best = LLONG_MAX;           // try every choice of one arc into each vertex
        vector<int> pick(n, -1);
        function<void(int, long long)> go = [&](int v, long long c) {
            if (v == n) {
                for (int s = 0; s < n; s++) { int x = s, k = 0; while (x != root && k <= n) x = arcs[pick[x]].from, k++; if (x != root) return; }
                best = min(best, c); return;
            }
            if (v == root) return go(v + 1, c);
            for (int i = 0; i < m; i++) if (arcs[i].to == v) pick[v] = i, go(v + 1, c + arcs[i].w);
        };
        go(0, 0);
        auto a = chuLiu(n, root, arcs); auto b = g.solve(root);
        CHECK(a.has_value() == (best != LLONG_MAX) && b.has_value() == a.has_value());
        if (a) { CHECK(*a == best && b->first == best); valid(n, root, g, b->second, best); }
    }
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 40 + 2, m = n * (rng() % 5 + 1);
        vector<Arc> arcs; DirectedMST g(n);
        for (int i = 0; i < m; i++) { int u = rng() % n, v = rng() % n; long long w = rng() % 30; arcs.push_back({u, v, w}); g.addEdge(u, v, w); }
        auto a = chuLiu(n, 0, arcs); auto b = g.solve(0);
        CHECK(a.has_value() == b.has_value());
        if (a) { CHECK(*a == b->first); valid(n, 0, g, b->second, *a); }
    }
    int n = 200000, m = 500000;
    DirectedMST g(n), ring(n);
    for (int i = 1; i < n; i++) g.addEdge(rng() % i, i, rng() % 1000000000), ring.addEdge(i, i % (n - 1) + 1, i), ring.addEdge(0, i, 1000000000 - i), ring.addEdge(min(i + 1, n - 1), i, i + 5);
    while ((int)g.edges.size() < m) g.addEdge(rng() % n, rng() % n, rng() % 1000);
    TIMED("random 2e5/5e5", 3, { auto r = g.solve(0); CHECK(r); valid(n, 0, g, r->second, r->first); });
    TIMED("ring 2e5", 3, { auto r = ring.solve(0); CHECK(r); valid(n, 0, ring, r->second, r->first); });
}
