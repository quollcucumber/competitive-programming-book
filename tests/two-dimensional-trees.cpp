#include "two-dimensional-trees/rect_max.hpp"
#include "two-dimensional-trees/rect_raise.hpp"
#include "two-dimensional-trees/rect_add_sum.hpp"
#include "two-dimensional-trees/compressed_fenwick.hpp"
#include "two-dimensional-trees/segment_of_fenwicks.hpp"
#include "two-dimensional-trees/dynamic_kth.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(11);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
double t0;
void lap(const char* s) { cerr << s << " " << now() - t0 << "\n"; t0 = now(); }
int main() {
    {   // the worked example
        CompressedFenwick f({{2, 7}, {5, 1}, {5, 6}, {8, 3}, {9, 7}});
        f.add(2, 7, 3); f.add(5, 1, 4); f.add(5, 6, 1); f.add(8, 3, 5); f.add(9, 7, 2);
        CHECK((f.ys[2] == vector<long long>{1, 6, 7}) && (f.ys[4] == vector<long long>{1, 3, 6, 7}));
        CHECK((f.t[2] == vector<long long>{0, 4, 5, 3}) && (f.t[4] == vector<long long>{0, 4, 9, 1, 15}));
        CHECK(f.prefix(9, 7) == 10 && f.sum(3, 9, 2, 8) == 6);
    }
    for (int it = 0; it < 4000; it++) {
        int n = rnd(1, 7), m = rnd(1, 7); long long V = it % 2 ? 3 : 1000000000;
        RectMax A(n, m); RaiseTree2D B(n, m); RectAddSum S(n, m);
        vector<vector<long long>> a(n, vector<long long>(m, LLONG_MIN)), b(n, vector<long long>(m)), s = b;
        for (int q = 0; q < 40; q++) {
            int r = rnd(0, n - 1), c = rnd(0, m - 1); long long v = rnd(-V, V);
            A.set(r, c, v); a[r][c] = v;
            int r1 = rnd(0, n), r2 = rnd(r1, n), c1 = rnd(0, m), c2 = rnd(c1, m); long long w = rnd(0, V);
            bool ok = r1 < r2 && c1 < c2;
            if (ok) B.raise(r1, r2, c1, c2, w);
            S.add(r1, r2, c1, c2, v);
            for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) b[i][j] = max(b[i][j], w), s[i][j] += v;
            r1 = rnd(0, n), r2 = rnd(r1, n), c1 = rnd(0, m), c2 = rnd(c1, m);
            long long x = LLONG_MIN, y = 0, z = 0;
            for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) x = max(x, a[i][j]), y = max(y, b[i][j]), z += s[i][j];
            CHECK(A.query(r1, r2, c1, c2) == x);
            if (r1 < r2 && c1 < c2) CHECK(B.query(r1, r2, c1, c2) == y);
            CHECK(S.sum(r1, r2, c1, c2) == z);
        }
    }
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 12), k = rnd(0, 12); long long X = it % 2 ? 4 : 1000000000000000000LL;
        vector<pair<long long, long long>> p; vector<pair<int, long long>> q; vector<long long> w(k), g(k, LLONG_MIN);
        for (int i = 0; i < k; i++) p.push_back({rnd(-X, X), rnd(-X, X)}), q.push_back({rnd(0, n - 1), p[i].second});
        CompressedFenwick f(p); SegmentOfFenwicks h(n, q);
        for (int o = 0; o < 40; o++) {
            if (k) { int i = rnd(0, k - 1), v = rnd(-9, 9); w[i] += v; f.add(p[i].first, p[i].second, v);
                     i = rnd(0, k - 1); g[i] = max<long long>(g[i], v); h.raise(q[i].first, q[i].second, v); }
            auto pick = [&](bool y) { if (k && rnd(0, 1)) { auto u = p[rnd(0, k - 1)]; return (y ? u.second : u.first) + rnd(0, 1); } return rnd(-X, X); };
            long long x1 = pick(0), x2 = pick(0), y1 = pick(1), y2 = pick(1);
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            int l = rnd(0, n), r = rnd(l, n); long long e = 0, d = LLONG_MIN;
            for (int i = 0; i < k; i++) {
                if (x1 <= p[i].first && p[i].first < x2 && y1 <= p[i].second && p[i].second < y2) e += w[i];
                if (l <= q[i].first && q[i].first < r && q[i].second < y2) d = max(d, g[i]);
            }
            CHECK(f.sum(x1, x2, y1, y2) == e); CHECK(h.query(l, r, y2) == d);
        }
    }
    for (int it = 0; it < 4000; it++) {
        int n = rnd(1, 12), C = it % 3 ? rnd(1, 9) : 1000000000; DynamicKth D(n, C); vector<int> a(n);
        for (int q = 0; q < 40; q++) {
            int i = rnd(0, n - 1); a[i] = rnd(0, 3) ? rnd(0, C - 1) : C - 1; D.set(i, a[i]);
            int l = rnd(0, n - 1), r = rnd(l + 1, n), k = rnd(0, r - l - 1);
            vector<int> b(a.begin() + l, a.begin() + r); sort(b.begin(), b.end());
            CHECK(D.kth(l, r, k) == b[k]);
        }
    }
    long long h = 0; const int q = 200000; t0 = now();
    auto two = [&](int n) { int a = rnd(0, n), b = rnd(0, n); return pair<int, int>(min(a, b), max(a, b)); };
    { RectMax A(1000, 1000); for (int i = 0; i < q; i++) { A.set(rnd(0, 999), rnd(0, 999), i); auto [a, b] = two(1000); auto [c, d] = two(1000); h += A.query(a, b, c, d) & 1; } } lap("rect max 1000^2");
    { RaiseTree2D A(1000, 1000); for (int i = 0; i < q / 10; i++) { auto [a, b] = two(999); auto [c, d] = two(999); A.raise(a, b + 1, c, d + 1, i); h += A.query(c, d + 1, a, b + 1); } } lap("rect raise 1000^2, 20000 ops");
    { RectAddSum A(1000, 1000); for (int i = 0; i < q; i++) { auto [a, b] = two(1000); auto [c, d] = two(1000); A.add(a, b, c, d, i); h += A.sum(c, d, a, b); } } lap("rect add sum 1000^2");
    { vector<pair<long long, long long>> p; for (int i = 0; i < q; i++) p.push_back({rnd(0, 1000000000), rnd(0, 1000000000)});
      CompressedFenwick f(p); lap("compressed build"); for (auto [x, y] : p) { f.add(x, y, 1); auto [a, b] = two(1000000000); auto [c, d] = two(1000000000); h += f.sum(a, b, c, d); } lap("compressed ops"); }
    { vector<pair<int, long long>> p; for (int i = 0; i < q; i++) p.push_back({rnd(0, q - 1), rnd(0, 1000000000)});
      SegmentOfFenwicks f(q, p); for (auto [x, y] : p) { f.raise(x, y, rnd(1, 9)); auto [a, b] = two(q); h += f.query(a, b, y) & 1; } } lap("segment of fenwicks");
    { DynamicKth D(100000, 200000); for (int i = 0; i < 200000; i++) { D.set(i % 100000, rnd(0, 199999)); if (i >= 100000) { int l = rnd(0, 99999), r = rnd(l + 1, 100000); h += D.kth(l, r, rnd(0, r - l - 1)); } } cerr << D.t.size() << " nodes\n"; } lap("dynamic kth");
    CHECK(h != 1);
}
