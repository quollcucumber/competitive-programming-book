#include "prefix-sums/prefix1d.hpp"
#include "prefix-sums/count_sum.hpp"
#include "prefix-sums/prefix2d.hpp"
#include "prefix-sums/prefix3d.hpp"
#include "prefix-sums/difference1d.hpp"
#include "prefix-sums/difference2d.hpp"
#include "prefix-sums/ramp.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(1);
int rnd(int a, int b) { return a + (int)(rng() % (b - a + 1)); }  // both ends included
pair<int, int> range(int n) { int l = rnd(0, n), r = rnd(0, n); return minmax({l, r}); }

int main() {
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, 9);
        vector<long long> a(n);
        for (auto& x : a) x = it % 20 ? rnd(-4, 4) : rnd(-1000000000, 1000000000) * 1000000LL;
        auto p = prefixSums(a);
        long long target = rnd(-6, 6), cnt = 0;
        for (int l = 0; l <= n; l++) {
            long long s = 0;
            CHECK(rangeSum(p, l, l) == 0);
            for (int r = l + 1; r <= n; r++) {
                s += a[r - 1];
                CHECK(rangeSum(p, l, r) == s);
                cnt += s == target;
            }
        }
        CHECK(subarraysWithSum(a, target) == cnt);

        Difference1D d(n);
        RampUpdates ramp(n);
        vector<long long> x(n, 0), y(n, 0);
        for (int k = rnd(0, 6); k--;) {
            auto [l, r] = range(n);
            int v = rnd(-9, 9);
            d.add(l, r, v);
            for (int i = l; i < r; i++) x[i] += v;
            tie(l, r) = range(n);
            ramp.add(l, r);
            for (int i = l; i < r; i++) y[i] += i - l + 1;
        }
        CHECK(d.values() == x);
        CHECK(ramp.values() == y);

        int R = rnd(0, 5), C = rnd(0, 5);
        vector<vector<int>> g(R, vector<int>(C));
        for (auto& row : g) for (auto& v : row) v = rnd(-9, 9);
        Prefix2D q(g, R, C);
        Difference2D e(R, C);
        vector<vector<long long>> z(R, vector<long long>(C, 0));
        for (int k = 0; k < 6; k++) {
            auto [r1, r2] = range(R);
            auto [c1, c2] = range(C);
            long long s = 0;
            int v = rnd(-9, 9);
            for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) s += g[i][j], z[i][j] += v;
            CHECK(q.sum(r1, c1, r2, c2) == s);
            e.add(r1, c1, r2, c2, v);
        }
        auto w = e.values();
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) CHECK(w[i][j] == z[i][j]);
        if (it % 5 == 0) {
            int X = rnd(1, 4), Y = rnd(1, 4), Z = rnd(1, 4);
            Prefix3D t(X, Y, Z);
            int b[4][4][4];
            for (int i = 0; i < X; i++) for (int j = 0; j < Y; j++) for (int k = 0; k < Z; k++)
                t.at(i + 1, j + 1, k + 1) = b[i][j][k] = rnd(-9, 9);
            t.build();
            for (int k = 0; k < 10; k++) {
                auto [x1, x2] = range(X);
                auto [y1, y2] = range(Y);
                auto [z1, z2] = range(Z);
                long long s = 0;
                for (int i = x1; i < x2; i++) for (int j = y1; j < y2; j++) for (int l = z1; l < z2; l++) s += b[i][j][l];
                CHECK(t.sum({x1, y1, z1}, {x2, y2, z2}) == s);
            }
        }
    }
    // the examples from the chapter
    CHECK(prefixSums({3, -1, 4, 1, -5, 2}) == (vector<long long>{0, 3, 2, 6, 7, 2, 4}));
    CHECK(subarraysWithSum({2, 1, -1, 2, 1, -3}, 3) == 3);
    CHECK(Prefix2D({{2, 1, 3, 1}, {0, 4, 1, 2}, {5, 1, 2, 0}}, 3, 4).sum(1, 1, 3, 3) == 8);

    auto t0 = chrono::steady_clock::now();
    int n = 200000;
    vector<long long> zero(n, 0), alt(n), rnds(n);
    for (int i = 0; i < n; i++) alt[i] = i % 2 ? 1000000000 : -1000000000, rnds[i] = rnd(-1000000000, 1000000000);
    CHECK(subarraysWithSum(zero, 0) == (long long)n * (n + 1) / 2);
    CHECK(subarraysWithSum(alt, 0) == 2LL * (n / 2) * (n / 2 + 1) / 2 - n / 2);
    subarraysWithSum(rnds, 5);
    int m = 2000;
    Difference2D big(m, m);
    for (int k = 0; k < 1000000; k++) {
        auto [r1, r2] = range(m);
        auto [c1, c2] = range(m);
        big.add(r1, c1, r2, c2, 1);
    }
    CHECK(big.values()[m / 2][m / 2] > 0);
    Prefix3D cube(200, 200, 200);
    for (int x = 1; x <= 200; x++) for (int y = 1; y <= 200; y++) for (int z = 1; z <= 200; z++) cube.at(x, y, z) = 1000000000;
    cube.build();
    CHECK(cube.sum({0, 0, 0}, {200, 200, 200}) == 8000000000000000LL);
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cerr << s << "s\n";
    CHECK(s < 5);
}
