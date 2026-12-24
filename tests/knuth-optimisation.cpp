#include "knuth-optimisation/interval.hpp"
#include "knuth-optimisation/layers.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

template <class W>
ll slowSplit(int n, W w) {
    vector<vector<ll>> f(n + 1, vector<ll>(n + 1, 0));
    for (int len = 2; len <= n; len++) for (int l = 0; l + len <= n; l++) {
        ll b = LLONG_MAX;
        for (int m = l + 1; m < l + len; m++) b = min(b, f[l][m] + f[m][l + len]);
        f[l][l + len] = b + w(l, l + len);
    }
    return f[0][n];
}
template <class C>
ll slowBlocks(int n, int k, C c) {
    const ll INF = 4e18;
    vector<ll> dp(n + 1, INF);
    dp[0] = 0;
    while (k--) {
        vector<ll> nx(n + 1, INF);
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++)
            if (dp[j] < INF) nx[i] = min(nx[i], dp[j] + c(j, i));
        dp = nx;
    }
    return dp[n];
}

int main() {
    mt19937 rng(7);
    for (int it = 0; it < 15000; it++) {
        int n = rng() % 14 + 1, k = rng() % n + 1, mx = rng() % 9 + 1;
        vector<ll> x(n + 1);
        for (int i = 1; i <= n; i++) x[i] = x[i - 1] + rng() % mx;
        vector<vector<ll>> pr(n, vector<ll>(n)), W(n + 1, vector<ll>(n + 1));
        for (auto& r : pr) for (auto& v : r) v = rng() % 4 ? 0 : rng() % 5;
        for (int j = 0; j < n; j++) for (int i = j + 1; i <= n; i++) {
            W[j][i] = W[j][i - 1];
            for (int p = j; p < i - 1; p++) W[j][i] += pr[p][i - 1];
        }
        ll target = rng() % 12;
        auto sum = [&](int l, int r) { return x[r] - x[l]; };
        auto sq = [&](int l, int r) { return (x[r] - x[l]) * (x[r] - x[l]); };
        auto pairs = [&](int l, int r) { return W[l][r]; };
        auto off = [&](int l, int r) { return llabs(x[r] - x[l] - target); };
        CHECK(cheapestSplitting(n, sum) == slowSplit(n, sum));
        CHECK(cheapestSplitting(n, sq) == slowSplit(n, sq));
        CHECK(cheapestSplitting(n, pairs) == slowSplit(n, pairs));
        CHECK(cutIntoBlocksKnuth(n, k, sq) == slowBlocks(n, k, sq));
        CHECK(cutIntoBlocksKnuth(n, k, pairs) == slowBlocks(n, k, pairs));
        CHECK(cutIntoBlocksKnuth(n, k, off) == slowBlocks(n, k, off));
    }
    auto line = [](int n, mt19937& g) {
        vector<ll> x(n + 1);
        for (int i = 1; i <= n; i++) x[i] = x[i - 1] + g() % 1000000;
        return x;
    };
    vector<ll> x = line(4000, rng);
    CHECK(cheapestSplitting(4000, [&](int l, int r) { return x[r] - x[l]; }) > 0);
    x = line(10000, rng);
    ll calls = 0;
    CHECK(cutIntoBlocksKnuth(10000, 5000, [&](int l, int r) {
        calls++;
        ll d = (x[r] - x[l]) / 1000;
        return d * d;
    }) > 0);
    CHECK(calls < 3LL * 10000 * 10000);
}
