#include "hungarian/hungarian.hpp"
#include "hungarian/max_weight.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 6, m = n + rng() % 3;
        int top = 1 + rng() % 20;
        vector<vector<ll>> c(n, vector<ll>(m)), w;
        for (auto& r : c) for (auto& x : r) x = (int)(rng() % (2 * top + 1)) - top;
        vector<ll> dp(1 << m, 1e9); dp[0] = 0;
        for (int mask = 0; mask < 1 << m; mask++) {
            int i = __builtin_popcount(mask);
            if (i < n) for (int j = 0; j < m; j++) if (!(mask >> j & 1)) dp[mask | 1 << j] = min(dp[mask | 1 << j], dp[mask] + c[i][j]);
        }
        ll best = 1e9;
        for (int mask = 0; mask < 1 << m; mask++) if (__builtin_popcount(mask) == n) best = min(best, dp[mask]);
        auto a = assignMin(c);
        CHECK(a.cost == best);
        ll dual = 0, sum = 0; set<int> used;
        for (int i = 0; i < n; i++) { CHECK(used.insert(a.colOf[i]).second); sum += c[i][a.colOf[i]]; dual += a.u[i]; }
        for (ll x : a.v) if (n) { CHECK(x <= 0); dual += x; }
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) CHECK(a.u[i] + a.v[j] <= c[i][j]);
        CHECK(sum == best && (n == 0 || dual == best));

        int p = rng() % 6, q = rng() % 6;
        w.assign(p, vector<ll>(q));
        for (auto& r : w) for (auto& x : r) x = (int)(rng() % 15) - 4;
        vector<ll> f(1 << q, 0);
        for (int i = 0; i < p; i++) for (int mask = (1 << q) - 1; mask >= 0; mask--)
            for (int j = 0; j < q; j++) if (mask >> j & 1) f[mask] = max(f[mask], f[mask ^ 1 << j] + w[i][j]);
        auto [b, pr] = maxWeightMatching(w);
        CHECK(b == (p ? f.back() : 0));
        ll s = 0; set<int> u2;
        for (int i = 0; i < p; i++) if (pr[i] != -1) { CHECK(pr[i] < q && u2.insert(pr[i]).second); s += w[i][pr[i]]; }
        CHECK(s == b);
    }
    for (int kind = 0; kind < 2; kind++) {
        int n = 800;
        vector<vector<ll>> c(n, vector<ll>(n));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) c[i][j] = kind ? (ll)(i + 1) * (j + 1) : (ll)(rng() % 2000000001) - 1000000000;
        auto a = assignMin(c);
        ll dual = 0;
        for (ll x : a.u) dual += x;
        for (ll x : a.v) dual += x;
        CHECK(dual == a.cost);
    }
}
