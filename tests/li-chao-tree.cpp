#include "li-chao-tree/li_chao.hpp"
#include "li-chao-tree/segments.hpp"
#include "li-chao-tree/forest.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(5);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int main() {
    const long long INF = LiChao::INF;
    {   // the worked example
        vector<long long> xs(8); iota(xs.begin(), xs.end(), 0);
        LiChao t(xs);
        t.addLine({1, 3}); t.addLine({-1, 9}); t.addLine({0, 4}); t.addLine({-2, 13});
        CHECK(t.t[1].b == 4 && t.t[2].b == 3 && t.t[3].b == 13);
        for (int x = 4; x < 16; x++) CHECK(t.t[x].b == INF);
        CHECK(t.query(5) == 3 && t.query(0) == 3);
    }
    for (int it = 0; it < 20000; it++) {
        long long X = it % 3 == 0 ? 6 : it % 3 == 1 ? 40 : 1000000000;
        long long A = it % 2 ? 3 : 1000000000, B = it % 2 ? 10 : 1000000000000000000LL;
        set<long long> s; int n = rnd(1, 12);
        for (int i = 0; i < n; i++) s.insert(rnd(-X, X));
        vector<long long> xs(s.begin(), s.end()); n = xs.size();
        LiChao t(xs); SegmentLiChao g(xs);
        vector<long long> f(n, INF), h(n, INF);
        for (int q = 0; q < 15; q++) {
            Line v{rnd(-A, A), rnd(-B, B)};
            t.addLine(v);
            int l = rnd(0, n), r = rnd(l, n);
            g.addSegment(l, r, v);
            for (int i = 0; i < n; i++) {
                f[i] = min(f[i], v.at(xs[i])); if (l <= i && i < r) h[i] = min(h[i], v.at(xs[i]));
                CHECK(t.query(i) == f[i]); CHECK(g.query(i) == h[i]);
            }
        }
    }
    for (int it = 0; it < 6000; it++) {
        long long lo = rnd(-9, 0), hi = rnd(1, 9);
        LiChaoForest F(lo, hi);
        int k = rnd(1, 8); vector<int> root(k); vector<vector<Line>> L(k);
        for (int i = 0; i < k; i++) for (int c = rnd(0, 6); c--; ) {
            Line v{rnd(-4, 4), rnd(-12, 12)}; L[i].push_back(v); root[i] = F.addLine(root[i], v.a, v.b);
        }
        while (true) {
            for (int i = 0; i < k; i++) for (long long x = lo; x < hi; x++) {
                long long b = INF; for (auto v : L[i]) b = min(b, v.at(x));
                CHECK(F.query(root[i], x) == b);
            }
            if (k == 1) break;
            int i = rnd(0, k - 2); k--;
            root[i] = F.merge(root[i], root[k]); L[i].insert(L[i].end(), L[k].begin(), L[k].end());
            if (rnd(0, 1)) { Line v{rnd(-4, 4), rnd(-12, 12)}; L[i].push_back(v); root[i] = F.addLine(root[i], v.a, v.b); }
        }
    }
    const int n = 200000; double t0 = now();
    auto lap = [&](const char* s) { cerr << s << " " << now() - t0 << "\n"; t0 = now(); };
    // Tangents of a parabola: every line is on the envelope.
    vector<long long> xs(n); for (int i = 0; i < n; i++) xs[i] = 2 * i;
    vector<long long> ks(n); iota(ks.begin(), ks.end(), 0); shuffle(ks.begin(), ks.end(), rng);
    LiChao t(xs); for (long long k : ks) t.addLine({-4 * k, 4 * k * k - 0});
    for (int i = 0; i < n; i++) CHECK(t.query(i) == -(4LL * i * i));
    lap("lines");
    SegmentLiChao g(xs);
    for (long long k : ks) { int l = rnd(0, n - 1); g.addSegment(l, rnd(l + 1, n), {-4 * k, 4 * k * k}); }
    for (int i = 0; i < n; i++) CHECK(g.query(i) >= -(4LL * i * i));
    lap("segments");
    LiChaoForest F(-1000000000, 1000000001);
    vector<int> r(n); 
    for (int i = 0; i < n; i++) { long long k = ks[i] * 4000 - 400000000; r[i] = F.addLine(0, -2 * k, k * k); }
    CHECK((int)F.t.size() == n + 1);
    for (int len = n; len > 1; len = (len + 1) / 2) for (int i = 0; i < len / 2; i++) r[i] = F.merge(r[i], r[len - 1 - i]);
    CHECK((int)F.t.size() == n + 1);
    for (int i = 0; i < n; i++) { long long k = i * 4000LL - 400000000; CHECK(F.query(r[0], k) == -k * k); }
    lap("forest");
}
