#include "matroids/oracles.hpp"
#include "matroids/greedy.hpp"
#include "matroids/intersection.hpp"
#include "matroids/weighted.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(5);
template <class M> bool indep(M& m, int mask, int s) {
    m.clear();
    for (int i = 0; i < s; i++) if (mask >> i & 1) { if (!m.canAdd(i)) return false; m.add(i); }
    return true;
}
bool acyclic(const GraphicMatroid& g, int mask) {  // independent definition: |E| = n - components
    vector<int> c(g.n); iota(c.begin(), c.end(), 0);
    for (int t = 0; t < g.n; t++) for (int i = 0; i < (int)g.edges.size(); i++) if (mask >> i & 1) {
        int a = min(c[g.edges[i].first], c[g.edges[i].second]);
        c[g.edges[i].first] = c[g.edges[i].second] = a;
    }
    int comps = 0; for (int i = 0; i < g.n; i++) comps += c[i] == i;
    return __builtin_popcount(mask) == g.n - comps;
}
template <class A, class B> void pairTest(A& a, B& b, int s) {
    vector<long long> w(s); for (auto& x : w) x = (long long)(rng() % 21) - 6;
    vector<char> ia(1 << s), ib(1 << s);
    vector<long long> best(s + 1, LLONG_MIN);
    int big = 0; long long g1 = 0;
    for (int m = 0; m < 1 << s; m++) {
        ia[m] = indep(a, m, s); ib[m] = indep(b, m, s);
        long long t = 0; for (int i = 0; i < s; i++) if (m >> i & 1) t += w[i];
        if (ia[m]) g1 = max(g1, t);
        if (ia[m] && ib[m]) { int k = __builtin_popcount(m); big = max(big, k); best[k] = max(best[k], t); }
    }
    auto g = heaviestIndependentSet(a, w);
    long long t = 0; int gm = 0; for (int x : g) t += w[x], gm |= 1 << x;
    CHECK(t == g1 && ia[gm]);
    auto I = matroidIntersection(s, a, b);
    int im = 0; for (int x : I) im |= 1 << x;
    CHECK((int)I.size() == big && ia[im] && ib[im]);
    auto r = weightedIntersection(w, a, b);
    CHECK((int)r.size() == big + 1);
    for (int k = 0; k <= big; k++) CHECK(r[k] == best[k]);
}
GraphicMatroid rg(int s, int n) { GraphicMatroid g; g.n = n; for (int i = 0; i < s; i++) g.edges.push_back({rng() % n, rng() % n}); return g; }
PartitionMatroid rp(int s, int c) { PartitionMatroid p; for (int i = 0; i < c; i++) p.limit.push_back(rng() % 3); for (int i = 0; i < s; i++) p.colour.push_back(rng() % c); return p; }
XorMatroid rx(int s, int b) { XorMatroid x; for (int i = 0; i < s; i++) x.value.push_back(rng() % (1 << b)); return x; }
int main() {
    { // example in the text: a=12 red, b=23 blue, c=13 green, d=34 blue
        GraphicMatroid g; g.n = 4; g.edges = {{0,1},{1,2},{0,2},{2,3}};
        PartitionMatroid p; p.colour = {0,1,2,1}; p.limit = {1,1,1};
        auto I = matroidIntersection(4, g, p);
        CHECK((I == vector<int>{0,2,3}));
    }
    for (int it = 0; it < 6000; it++) {
        int s = rng() % 9;
        auto g = rg(s, 1 + rng() % 6), h = rg(s, 1 + rng() % 6);
        auto p = rp(s, 1 + rng() % 4), q = rp(s, 1 + rng() % 4);
        auto x = rx(s, 1 + rng() % 4);
        for (int m = 0; m < 1 << s; m++) {
            CHECK(indep(g, m, s) == acyclic(g, m));
            bool ok = true; for (int t = m; t; t = (t - 1) & m) { unsigned long long v = 0; for (int i = 0; i < s; i++) if (t >> i & 1) v ^= x.value[i]; ok &= v != 0; }
            CHECK(ok == indep(x, m, s));
        }
        pairTest(g, p, s); pairTest(g, h, s); pairTest(x, p, s); pairTest(p, q, s); pairTest(x, g, s);
    }
    { int s = 2000, n = 151; auto g = rg(s, n);
      PartitionMatroid p; for (int i = 0; i < s; i++) p.colour.push_back(rng() % 150); p.limit.assign(150, 1);
      auto t0 = clock(); auto I = matroidIntersection(s, g, p);
      cerr << "big " << I.size() << " " << double(clock() - t0) / CLOCKS_PER_SEC << "\n"; CHECK(I.size() >= 140);
      CHECK(double(clock() - t0) / CLOCKS_PER_SEC < 5); }
    { int s = 300, n = 41; auto g = rg(s, n); auto p = rp(s, 40); p.limit.assign(40, 1); vector<long long> w(s); for (auto& x : w) x = rng() % 1000000;
      auto t0 = clock(); auto r = weightedIntersection(w, g, p); cerr << "wbig " << r.size() << " " << double(clock() - t0) / CLOCKS_PER_SEC << "\n"; }
}
