#include "sparse-table/sparse_table.hpp"
#include "sparse-table/disjoint_sparse_table.hpp"
#include "sparse-table/sparse_table_2d.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937 rng(13);
    auto rnd = [&](int n) { return (int)(rng() % n); };
    auto mn = [](int a, int b) { return min(a, b); };
    auto gc = [](int a, int b) { return __gcd(a, b); };
    auto cat = [](const string& a, const string& b) { return a + b; };  // not commutative
    for (int it = 0; it < 6000; it++) {
        int n = rnd(20);
        vector<int> a(n), g(n), id(n);
        vector<string> s(n);
        for (int i = 0; i < n; i++) { a[i] = rnd(9) - 4; g[i] = rnd(40); s[i] = 'a' + rnd(26); id[i] = i; }
        auto better = [&](int i, int j) { return a[j] < a[i] ? j : i; };  // leftmost minimum
        SparseTable<int, decltype(mn)> S(a, mn);
        SparseTable<int, decltype(gc)> G(g, gc);
        SparseTable<int, decltype(better)> P(id, better);
        DisjointSparseTable<string, decltype(cat)> D(s, cat);
        for (int l = 0; l < n; l++) {
            int m = a[l], h = 0;
            string c;
            for (int r = l + 1; r <= n; r++) {
                m = min(m, a[r - 1]); h = __gcd(h, g[r - 1]); c += s[r - 1];
                CHECK(S.query(l, r) == m && G.query(l, r) == h && D.query(l, r - 1) == c);
                CHECK(P.query(l, r) == min_element(a.begin() + l, a.begin() + r) - a.begin());
            }
        }
    }
    for (int it = 0; it < 2000; it++) {
        int n = 1 + rnd(7), m = 1 + rnd(7);
        vector<vector<int>> a(n, vector<int>(m));
        for (auto& r : a) for (int& x : r) x = rnd(60);
        SparseTable2D T(a);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) for (int x = i + 1; x <= n; x++) for (int y = j + 1; y <= m; y++) {
            int b = INT_MAX;
            for (int p = i; p < x; p++) for (int q = j; q < y; q++) b = min(b, a[p][q]);
            CHECK(b == T.query(i, j, x, y));
        }
    }
    const int N = 1000000;
    vector<int> a(N);
    for (int i = 0; i < N; i++) a[i] = i ^ 0x5555;
    SparseTable<int, decltype(mn)> S(a, mn);
    auto add = [](long long x, long long y) { return x + y; };
    vector<long long> b(N, 1);
    DisjointSparseTable<long long, decltype(add)> D(b, add);
    for (int q = 0; q < 3000000; q++) {
        int l = rnd(N), r = rnd(N);
        if (l > r) swap(l, r);
        CHECK(D.query(l, r) == r - l + 1);
        CHECK(S.query(l, r + 1) <= min(a[l], a[r]));
    }
    vector<vector<int>> big(1000, vector<int>(1000));
    for (int i = 0; i < 1000; i++) for (int j = 0; j < 1000; j++) big[i][j] = i + j;
    SparseTable2D T(big);
    for (int q = 0; q < 1000000; q++) {
        int i = rnd(1000), j = rnd(1000), x = i + 1 + rnd(1000 - i), y = j + 1 + rnd(1000 - j);
        CHECK(T.query(i, j, x, y) == i + j);
    }
}
