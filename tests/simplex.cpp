#include "simplex/simplex.hpp"
#include "simplex/matrix_game.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long double ld;
mt19937 rng(3);
// brute force: every vertex is the intersection of n tight constraints (including x_j >= 0). x in a big box.
bool solveSys(vector<vector<ld>> a, vector<ld>& x) {
    int n = a.size();
    for (int c = 0; c < n; c++) {
        int p = c; for (int i = c; i < n; i++) if (fabsl(a[i][c]) > fabsl(a[p][c])) p = i;
        if (fabsl(a[p][c]) < 1e-9) return false;
        swap(a[p], a[c]);
        for (int i = 0; i < n; i++) if (i != c) { ld f = a[i][c] / a[c][c]; for (int j = c; j <= n; j++) a[i][j] -= f * a[c][j]; }
    }
    x.resize(n); for (int i = 0; i < n; i++) x[i] = a[i][n] / a[i][i];
    return true;
}
pair<bool, ld> brute(vector<vector<ld>> A, vector<ld> b, vector<ld> c, ld box) {
    int n = c.size();
    if (box > 0) { A.push_back(vector<ld>(n, 1)); b.push_back(box); }
    for (int j = 0; j < n; j++) { vector<ld> r(n, 0); r[j] = -1; A.push_back(r); b.push_back(0); }
    int k = A.size(); bool any = false; ld best = 0;
    for (int m = 0; m < 1 << k; m++) if (__builtin_popcount(m) == n) {
        vector<vector<ld>> s; for (int i = 0; i < k; i++) if (m >> i & 1) { s.push_back(A[i]); s.back().push_back(b[i]); }
        vector<ld> x; if (!solveSys(s, x)) continue;
        bool ok = true; for (int i = 0; i < k; i++) { ld t = 0; for (int j = 0; j < n; j++) t += A[i][j] * x[j]; ok &= t <= b[i] + 1e-7; }
        if (!ok) continue;
        ld v = 0; for (int j = 0; j < n; j++) v += c[j] * x[j];
        if (!any || v > best) best = v;
        any = true;
    }
    return {any, best};
}
int main() {
    { Simplex s({{1,1},{1,3},{1,0}}, {4,9,3}, {3,2}); CHECK(s.solve() == Simplex::OPTIMAL);
      CHECK(fabsl(s.value - 11) < 1e-9 && fabsl(s.x[0]-3) < 1e-9 && fabsl(s.x[1]-1) < 1e-9);
      CHECK(fabsl(s.y[0]-2) < 1e-9 && fabsl(s.y[1]) < 1e-9 && fabsl(s.y[2]-1) < 1e-9); }
    { // Beale's cycling example
      Simplex s({{0.25L,-60,-1/25.0L,9},{0.5L,-90,-1/50.0L,3},{0,0,1,0}}, {0,0,1}, {0.75L,-150,0.02L,-6});
      CHECK(s.solve() == Simplex::OPTIMAL && fabsl(s.value - 0.05L) < 1e-9); }
    int cnt[3] = {0,0,0};
    for (int it = 0; it < 30000; it++) {
        int n = 1 + rng() % 3, m = rng() % 5;
        vector<vector<ld>> A(m, vector<ld>(n)); vector<ld> b(m), c(n);
        for (auto& r : A) for (auto& v : r) v = (int)(rng() % 9) - 4;
        for (auto& v : b) v = (int)(rng() % 13) - 5;
        for (auto& v : c) v = (int)(rng() % 9) - 4;
        Simplex s(A, b, c); auto st = s.solve(); cnt[st]++;
        auto [f1, v1] = brute(A, b, c, 1e4); auto v2 = brute(A, b, c, 2e4).second;
        if (st == Simplex::INFEASIBLE) { CHECK(!f1); continue; }
        CHECK(f1);
        if (st == Simplex::UNBOUNDED) { CHECK(v2 > v1 + 1); continue; }
        CHECK(fabsl(v1 - v2) < 1e-6 && fabsl(s.value - v1) < 1e-6);
        ld px = 0, dy = 0;
        for (int j = 0; j < n; j++) { CHECK(s.x[j] > -1e-7); px += c[j] * s.x[j]; ld t = 0; for (int i = 0; i < m; i++) t += A[i][j] * s.y[i]; CHECK(t > c[j] - 1e-7); }
        for (int i = 0; i < m; i++) { CHECK(s.y[i] > -1e-7); dy += b[i] * s.y[i]; ld t = 0; for (int j = 0; j < n; j++) t += A[i][j] * s.x[j]; CHECK(t < b[i] + 1e-7); }
        CHECK(fabsl(px - s.value) < 1e-6 && fabsl(dy - s.value) < 1e-6);
    }
    cerr << cnt[0] << " " << cnt[1] << " " << cnt[2] << "\n"; CHECK(cnt[0] > 1000 && cnt[1] > 1000 && cnt[2] > 1000);
    { auto [v, p] = solveGame({{3,-1},{-2,1}}); CHECK(fabsl(v - 1/7.0L) < 1e-9 && fabsl(p[0] - 3/7.0L) < 1e-9); }
    for (int it = 0; it < 5000; it++) { // 2 x k games: best p by checking all breakpoints
        int k = 1 + rng() % 5; vector<vector<ld>> g(2, vector<ld>(k)); for (auto& r : g) for (auto& v : r) v = (int)(rng() % 21) - 10;
        vector<ld> cand{0, 1};
        for (int i = 0; i < k; i++) for (int j = 0; j < i; j++) { ld d = (g[0][i]-g[1][i]) - (g[0][j]-g[1][j]); if (d != 0) { ld t = (g[1][j]-g[1][i]) / d; if (t > 0 && t < 1) cand.push_back(t); } }
        ld best = -1e18; for (ld t : cand) { ld w = 1e18; for (int j = 0; j < k; j++) w = min(w, t * g[0][j] + (1 - t) * g[1][j]); best = max(best, w); }
        auto [v, p] = solveGame(g); CHECK(fabsl(v - best) < 1e-8 && fabsl(p[0] + p[1] - 1) < 1e-8);
        ld w = 1e18; for (int j = 0; j < k; j++) w = min(w, p[0] * g[0][j] + p[1] * g[1][j]); CHECK(fabsl(w - v) < 1e-8);
    }
    for (int it = 0; it < 200; it++) { // interval matrices give integer answers
        int n = 1 + rng() % 12, m = 1 + rng() % 12; vector<vector<ld>> A(m, vector<ld>(n, 0)); vector<ld> b(m), c(n);
        for (auto& r : A) { int l = rng() % n, q = l + rng() % (n - l); for (int j = l; j <= q; j++) r[j] = 1; }
        A.push_back(vector<ld>(n, 1)); b.push_back(10);
        for (auto& v : b) v = rng() % 10;
        for (auto& v : c) v = rng() % 10;
        Simplex s(A, b, c); CHECK(s.solve() == Simplex::OPTIMAL);
        for (ld v : s.x) CHECK(fabsl(v - roundl(v)) < 1e-7);
    }
    { int n = 200, m = 200; vector<vector<ld>> A(m, vector<ld>(n)); vector<ld> b(m), c(n);
      for (auto& r : A) { for (auto& v : r) v = rng() % 100; }
      for (auto& v : b) v = 1000000 + rng() % 1000;
      for (auto& v : c) v = 1000 + rng() % 100;
      auto t = clock(); Simplex s(A, b, c); CHECK(s.solve() == Simplex::OPTIMAL); ld d = 0; for (int i = 0; i < m; i++) d += b[i] * s.y[i]; CHECK(fabsl(d - s.value) < 1e-5);
      double e = double(clock() - t) / CLOCKS_PER_SEC; cerr << "big " << e << "\n"; CHECK(e < 3); }
}
