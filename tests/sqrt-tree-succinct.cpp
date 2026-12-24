#include "sqrt-tree-succinct/sqrt_tree.hpp"
#include "sqrt-tree-succinct/bitmask_rmq.hpp"
#include "sqrt-tree-succinct/shape_rmq.hpp"
#include "sqrt-tree-succinct/ladder.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
struct Aff { unsigned a, b; bool operator==(const Aff& o) const { return a == o.a && b == o.b; } };
int main() {
    mt19937 rng(9);
    auto comp = [](const Aff& f, const Aff& g) { return Aff{f.a * g.a, f.b * g.a + g.b}; };  // f then g
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % (it % 10 ? 40 : 700), range = it % 3 == 0 ? 3 : it % 3 == 1 ? 50 : 1000000000;
        vector<int> a(n); for (auto& x : a) x = rng() % range;
        if (it % 7 == 0) sort(a.begin(), a.end());
        if (it % 11 == 0) sort(a.rbegin(), a.rend());
        vector<Aff> f(n); for (auto& x : f) x = {(unsigned)rng(), (unsigned)rng()};
        SqrtTree s(f, comp); BitmaskRMQ<int> b(a); ShapeRMQ<int> h(a);
        for (int l = 0; l < n; l++) { if (n > 60 && rng() % 10) continue; Aff c = f[l]; int m = l;
            for (int r = l; r < n; r++) { if (r > l) { c = comp(c, f[r]); if (a[r] < a[m]) m = r; }
                CHECK(s.query(l, r) == c); CHECK(b.query(l, r) == m); CHECK(h.query(l, r) == m); } }
    }
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 30, w = 1 + rng() % 6; vector<int> id(n), par(n, -1); iota(id.begin(), id.end(), 0); shuffle(id.begin(), id.end(), rng);
        for (int i = 1; i < n; i++) par[id[i]] = id[max(0, i - 1 - (int)(rng() % w))];
        LevelAncestor L(par);
        for (int v = 0; v < n; v++) { int u = v; for (int k = 0; k <= n; k++) { CHECK(L.kth(v, k) == u); if (u != -1) u = par[u]; } }
        CHECK((int)L.ladder.size() <= 2 * n);
    }
    int n = 1000000, Q = 5000000; vector<int> a(n), ql(Q), qr(Q); for (auto& x : a) x = rng(); for (int i = 0; i < Q; i++) { ql[i] = rng() % n; qr[i] = rng() % n; if (ql[i] > qr[i]) swap(ql[i], qr[i]); }
    auto tm = [&](const char* nm, auto build) { auto t = clock(); auto s = build(); double b = double(clock() - t) / CLOCKS_PER_SEC; t = clock(); long long sum = 0; for (int i = 0; i < Q; i++) sum += s(ql[i], qr[i]); double q = double(clock() - t) / CLOCKS_PER_SEC; cerr << nm << " build " << b << " query " << q << " " << sum << "\n"; CHECK(b < 3 && q < 3); return sum; };
    auto mn = [](int x, int y) { return min(x, y); };
    auto s1 = tm("sqrt", [&] { return [s = make_shared<SqrtTree<int, decltype(mn)>>(a, mn)](int l, int r) { return s->query(l, r); }; });
    auto s2 = tm("mask", [&] { return [&a, s = make_shared<BitmaskRMQ<int>>(a)](int l, int r) { return a[s->query(l, r)]; }; });
    auto s3 = tm("shape", [&] { return [&a, s = make_shared<ShapeRMQ<int>>(a)](int l, int r) { return a[s->query(l, r)]; }; });
    CHECK(s1 == s2 && s2 == s3);
    vector<int> par(n, -1); for (int i = 1; i < n; i++) par[i] = max(0, i - 1 - (int)(rng() % 3));
    tm("ladder", [&] { return [s = make_shared<LevelAncestor>(par)](int l, int r) { return s->kth(r, l % (s->depth[r] + 1)); }; });
}
