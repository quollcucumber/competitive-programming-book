#include "monotone-queue-smawk/online_convex.hpp"
#include "monotone-queue-smawk/online_concave.hpp"
#include "monotone-queue-smawk/smawk.hpp"
#include "monotone-queue-smawk/min_plus.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

template <class C>
vector<ll> slow(int n, C cost) {
    vector<ll> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        dp[i] = LLONG_MAX;
        for (int j = 0; j < i; j++) dp[i] = min(dp[i], dp[j] + cost(j, i));
    }
    return dp;
}
int main() {
    mt19937 rng(5);
    CHECK(lineBreaks(0, [](int, int) { return 1LL; }) == vector<ll>{0});
    CHECK(lineBreaksConcave(0, [](int, int) { return 1LL; }) == vector<ll>{0});
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 16 + 1, mx = rng() % 9 + 1;
        ll L = rng() % 15, C = rng() % 20;
        vector<ll> x(n + 1), u(n + 1), g(40 * 16);
        for (int i = 1; i <= n; i++) x[i] = x[i - 1] + rng() % mx, u[i] = (int)(rng() % 21) - 10;
        auto cube = [&](int j, int i) { ll d = llabs(x[i] - x[j] - L); return d * d * d + C; };
        auto lin = [&](int j, int i) { return llabs(x[i] - x[j] - L) + u[j] + u[i]; };
        CHECK(lineBreaks(n, cube) == slow(n, cube));
        CHECK(lineBreaks(n, lin) == slow(n, lin));
        // random concave non-decreasing g plus terms in one endpoint
        ll step = rng() % 12;
        for (size_t i = 1; i < g.size(); i++) {
            g[i] = g[i - 1] + step;
            if (step > 0 && rng() % 3 == 0) step--;
        }
        auto conc = [&](int j, int i) { return g[x[i] - x[j]] + u[j]; };
        CHECK(lineBreaksConcave(n, conc) == slow(n, conc));

        int r = rng() % 9, m = rng() % 9 + 1;            // Monge matrix from non-negative density
        vector<vector<ll>> A(r, vector<ll>(m));
        for (int j = 0; j < m && r; j++) A[0][j] = rng() % 9;
        for (int i = 1; i < r; i++) {
            ll s = rng() % 9;
            for (int j = 0; j < m; j++) A[i][j] = A[i - 1][j] + s, s -= rng() % 3 ? 0 : rng() % 4;
        }
        auto ans = rowMinima(r, m, [&](int i, int j) { return A[i][j]; });
        for (int i = 0; i < r; i++)
            CHECK(ans[i] == min_element(A[i].begin(), A[i].end()) - A[i].begin());

        int p = rng() % 9 + 1, q = rng() % 9 + 1;
        vector<ll> a(p), b(q), c(p + q - 1, LLONG_MAX);
        ll d = (int)(rng() % 20) - 15;
        a[0] = (int)(rng() % 20) - 10;
        for (int i = 1; i < p; i++) a[i] = a[i - 1] + d, d += rng() % 4;
        for (auto& v : b) v = (int)(rng() % 41) - 20;
        for (int i = 0; i < p; i++) for (int j = 0; j < q; j++) c[i + j] = min(c[i + j], a[i] + b[j]);
        CHECK(minPlusConvex(a, b) == c);
    }
    int n = 500000;
    vector<ll> x(n + 1);
    for (int i = 1; i <= n; i++) x[i] = x[i - 1] + rng() % 30;
    CHECK(lineBreaks(n, [&](int j, int i) { ll d = llabs(x[i] - x[j] - 1000); return min(d, 100000LL) * d; })[n] >= 0);
    CHECK(lineBreaks(n, [&](int j, int i) { ll d = (i - j); return d * d + 100; })[n] > 0);
    CHECK(lineBreaksConcave(n, [&](int j, int i) { return (ll)(1000 * sqrtl(x[i] - x[j])) + x[j] % 7; })[n] >= 0);
    ll calls = 0;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; i++) a[i] = 1LL * i * i, b[i] = rng() % 1000000000;
    rowMinima(n, n, [&](int i, int j) { calls++; return 1LL * (i - j) * (i - j) + b[j]; });
    cerr << "smawk calls " << calls << "\n";
    CHECK(calls < 8LL * n);
    CHECK(minPlusConvex(a, b).size() == size_t(2 * n - 1));
}
