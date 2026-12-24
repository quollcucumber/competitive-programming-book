#include "aliens-trick/penalty.hpp"
#include "aliens-trick/segments.hpp"
#include "aliens-trick/splice.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

template <class C>
vector<ll> slowBlocks(int n, C cost) {
    vector<vector<ll>> f(n + 1, vector<ll>(n + 1, LLONG_MAX / 4));
    f[0][0] = 0;
    for (int t = 1; t <= n; t++) for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++)
        f[t][i] = min(f[t][i], f[t - 1][j] + cost(j, i));
    vector<ll> r(n + 1);
    for (int t = 0; t <= n; t++) r[t] = f[t][n];
    return r;
}
vector<ll> slowSegments(const vector<ll>& a) {
    int n = a.size();
    vector<ll> best(n + 1, LLONG_MIN);
    for (int taken = 0; taken < 1 << n; taken++) {
        ll sum = 0; int lo = 0, hi = 0;      // runs, elements
        for (int i = 0; i < n; i++) if (taken >> i & 1) sum += a[i], hi++, lo += !i || !(taken >> (i - 1) & 1);
        for (int k = lo; k <= hi; k++) best[k] = max(best[k], sum);
    }
    return best;
}
int main() {
    mt19937 rng(8);
    int spliced = 0;
    CHECK(bestSegments({}, 0) == 0);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 11 + 1, mx = rng() % 6 + 1;
        ll D = rng() % 12;
        vector<ll> x(n + 1), y(n + 1);
        for (int i = 1; i <= n; i++) x[i] = x[i - 1] + rng() % mx, y[i] = y[i - 1] + rng() % 4;
        auto one = [&](int j, int i) { ll d = x[i] - x[j] - D; return d * d; };
        auto two = [&](int j, int i) { return (x[i] - x[j]) * (y[i] - y[j]); };
        auto three = [&](int j, int i) { return llabs(x[i] - x[j] - D); };
        auto run = [&](auto cost) {
            ll big = 1;
            for (int j = 0; j < n; j++) for (int i = j + 1; i <= n; i++) big = max(big, cost(j, i));
            auto f = slowBlocks(n, cost);
            for (int k = 1; k <= n; k++) {
                auto g = cutExactly(n, k, -2 * big, big, cost);
                CHECK((int)g.size() == k + 1 && g[0] == 0 && g[k] == n);
                ll s = 0;
                for (int t = 1; t <= k; t++) {
                    CHECK(g[t - 1] < g[t]);
                    s += cost(g[t - 1], g[t]);
                }
                CHECK(s == f[k]);
                if (k > 1 && k < n) spliced += f[k - 1] - f[k] == f[k] - f[k + 1];
            }
        };
        run(one); run(two); run(three);
        vector<ll> a(n);
        for (auto& v : a) v = (int)(rng() % 13) - 6;
        if (it % 50 == 0) for (auto& v : a) v = -5;
        auto b = slowSegments(a);
        for (int k = 0; k <= n; k++) CHECK(bestSegments(a, k) == b[k]);
    }
    CHECK(spliced > 1000);
    int n = 200000;
    vector<ll> a(n), x(n + 1);
    for (auto& v : a) v = (int)(rng() % 2000000001) - 1000000000;
    bestSegments(a, 1); bestSegments(a, n / 5);
    n = 50000;
    for (int i = 1; i <= n; i++) x[i] = x[i - 1] + rng() % 20 + 1;
    x.resize(n + 1);
    auto c = [&](int j, int i) { ll d = x[i] - x[j]; return d * d; };
    CHECK((int)cutExactly(n, 777, 0, x[n] * x[n], c).size() == 778);
}
