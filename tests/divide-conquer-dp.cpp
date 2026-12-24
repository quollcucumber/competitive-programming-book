#include "divide-conquer-dp/blocks.hpp"
#include "divide-conquer-dp/moving_window.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

template <class F>
ll slow(int n, int k, F cost) {
    const ll INF = 4e18;
    vector<ll> dp(n + 1, INF);
    dp[0] = 0;
    while (k--) {
        vector<ll> nx(n + 1, INF);
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++)
            if (dp[j] < INF) nx[i] = min(nx[i], dp[j] + cost(j, i));
        dp = nx;
    }
    return dp[n];
}

int main() {
    mt19937 rng(1);
    long long moves = 0;
    for (int it = 0; it < 15000; it++) {
        int n = rng() % 13 + 1, k = rng() % n + 1, m = rng() % 6 + 1;
        vector<int> a(n);
        for (auto& x : a) x = rng() % m;
        auto inv = [&](int j, int i) {
            ll c = 0;
            for (int p = j; p < i; p++) for (int q = p + 1; q < i; q++) c += a[p] > a[q];
            return c;
        };
        ll want = slow(n, k, inv);
        CHECK(cutIntoBlocks(n, k, inv) == want);
        CHECK(cutIntoBlocks(n, k, InversionWindow(a, m)) == want);
        vector<ll> pre(n + 1);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
        ll target = rng() % 10;
        auto cube = [&](int j, int i) { ll d = llabs(pre[i] - pre[j] - target); return d * d * d; };
        CHECK(cutIntoBlocks(n, k, cube) == slow(n, k, cube));
    }
    {
        int n = 100000, k = 10;
        vector<int> a(n);
        for (auto& x : a) x = rng() % n;
        InversionWindow w(a, n);
        auto counted = [&](int j, int i) {
            moves += abs(w.l - j) + abs(w.r - i);
            return w(j, i);
        };
        CHECK(cutIntoBlocks(n, k, counted) > 0);
        cerr << "moves " << moves << "\n";
        CHECK(moves < 5LL * k * n * 17);
        vector<ll> pre(n + 1);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i] % 1000;
        auto sq = [&](int j, int i) { ll d = pre[i] - pre[j]; return d * d; };
        CHECK(cutIntoBlocks(n, 50, sq) > 0);
    }
}
