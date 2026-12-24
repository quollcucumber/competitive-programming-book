#include "convex-hull-trick/monotone_hull.hpp"
#include "convex-hull-trick/shipments.hpp"
#include "convex-hull-trick/hull_search.hpp"
#include "convex-hull-trick/dynamic_hull.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

ll slowShipping(const vector<ll>& w, ll C) {
    int n = w.size();
    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) {
        ll c = C;
        for (int k = j + 1; k <= i; k++) c += w[k - 1] * (i - k);
        dp[i] = min(dp[i], dp[j] + c);
    }
    return dp[n];
}

int main() {
    mt19937_64 rng(1);
    auto R = [&](ll a, ll b) { return a + (ll)(rng() % (unsigned long long)(b - a + 1)); };
    CHECK(cheapestShipping({}, 5) == 0);
    for (int it = 0; it < 20000; it++) {
        vector<ll> w(R(0, 12));
        ll top = R(0, 9);
        for (auto& x : w) x = R(0, top);
        ll C = R(0, 40);
        CHECK(cheapestShipping(w, C) == slowShipping(w, C));
    }
    for (int it = 0; it < 30000; it++) {
        int q = R(1, 40);
        ll lim = it % 3 == 0 ? 3 : it % 3 == 1 ? 12 : 1000000000;
        vector<pair<ll, ll>> lines;
        HullDeque a; HullSearch s; DynamicHull d;
        auto best = [&](ll x) {
            ll r = LLONG_MAX;
            for (auto [m, b] : lines) r = min(r, m * x + b);
            return r;
        };
        ll m = R(-lim, lim), x = R(-lim, lim);
        for (int i = 0; i < q; i++) {
            if (i == 0 || rng() % 2) {
                m -= R(0, max<ll>(1, lim / 20));
                ll b = R(-lim, lim);
                lines.push_back({m, b});
                a.add(m, b); s.add(m, b);
            } else {
                x += R(0, max<ll>(1, lim / 20));
                CHECK(a.query(x) == best(x));
                ll y = R(-lim, lim);
                CHECK(s.queryAny(y) == best(y));
            }
        }
        lines.clear();
        for (int i = 0; i < q; i++) {
            ll mm = R(-lim, lim), b = R(-lim, lim);
            lines.push_back({mm, b});
            d.add(mm, b);
            for (int t = 0; t < 4; t++) { ll y = R(-lim, lim); CHECK(d.query(y) == best(y)); }
            CHECK(d.query(-lim) == best(-lim) && d.query(lim) == best(lim));
        }
    }
    auto t0 = chrono::steady_clock::now();
    vector<ll> w(1000000);
    for (auto& v : w) v = R(0, 1000);
    CHECK(cheapestShipping(w, 1000000) > 0);
    DynamicHull d; HullSearch s;
    ll sum = 0;
    for (int i = 0; i < 500000; i++) {
        ll k = R(-1000000, 1000000);
        d.add(k, k * k / 4 + R(0, 5));        // tangent-like, so the hull stays large
        ll j = 500000 - i;
        s.add(2 * j, j * j);
        sum += d.query(R(-1000000, 1000000)) + s.queryAny(R(-1000000, 1000000));
    }
    CHECK(d.hull.size() > 100000 && sum != 0);
    CHECK(chrono::duration<double>(chrono::steady_clock::now() - t0).count() < 5);
}
