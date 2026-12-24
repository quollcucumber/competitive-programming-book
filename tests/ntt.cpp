#include "ntt/ntt.hpp"
#include "ntt/three_mods.hpp"
#include "ntt/online.hpp"
#include "ntt/relaxed.hpp"
#include "ntt/product.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
vector<ll> brute(const vector<ll>& a, const vector<ll>& b, ll m) {
    if (a.empty() || b.empty()) return {};
    vector<ll> c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++)
        c[i + j] = (c[i + j] + (__int128)a[i] * b[j]) % m;
    return c;
}
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int main() {
    mt19937_64 rng(1);
    for (int lg = 0; lg <= 7; lg++) {
        int n = 1 << lg;
        vector<ll> a(n);
        for (ll& x : a) x = rng() % MOD;
        auto y = a;
        ntt(y);
        ll w = power(3, (MOD - 1) / n);
        for (int k = 0; k < n; k++) {
            ll s = 0;
            for (int j = 0; j < n; j++) s = (s + a[j] * power(w, (ll)j * k)) % MOD;
            CHECK(s == y[k]);
        }
        ntt(y, true);
        CHECK(y == a);
    }
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 45, k = rng() % 45;
        vector<ll> a(n), b(k);
        for (ll& x : a) x = it % 7 ? rng() % MOD : MOD - 1;
        for (ll& x : b) x = it % 7 ? rng() % MOD : MOD - 1;
        CHECK(brute(a, b, MOD) == multiply(a, b));
        ll m = it % 3 == 0 ? 1000000007 : it % 3 == 1 ? 1LL << 31 : 1 + rng() % (1LL << 31);
        for (ll& x : a) x = it % 5 ? rng() % m : m - 1;
        for (ll& x : b) x = it % 5 ? rng() % m : m - 1;
        CHECK(brute(a, b, m) == multiplyAnyMod(a, b, m));
        // online
        vector<ll> c(n), g(n + rng() % 3), f(n);
        for (ll& x : c) x = rng() % MOD;
        for (ll& x : g) x = rng() % MOD;
        for (int i = 0; i < n; i++) {
            f[i] = c[i];
            for (int j = 1; j <= i; j++) f[i] = (f[i] + g[j] * f[i - j]) % MOD;
        }
        CHECK(f == solveOnline(c, g));
    }
    for (int it = 0; it < 1500; it++) {
        int n = 1 << (rng() % 8);
        vector<ll> c(n), d(n), f(n), g(n), F(n), G(n);
        for (ll& x : c) x = rng() % MOD;
        for (ll& x : d) x = rng() % MOD;
        auto leaf = [&](vector<ll>& p, vector<ll>& q) {
            return [&](int i, ll h) { p[i] = (h + c[i]) % MOD; q[i] = (h * d[i] + 7 + i) % MOD; };
        };
        auto slow = leaf(F, G);
        for (int i = 0; i < n; i++) {
            ll h = 0;
            for (int j = 0; j < i; j++) h = (h + F[j] * G[i - 1 - j]) % MOD;
            slow(i, h);
        }
        solveRelaxed(f, g, leaf(f, g));
        CHECK(f == F && g == G);
    }
    for (int it = 0; it < 1000; it++) {
        vector<vector<ll>> p(rng() % 12);
        vector<ll> want = {1};
        for (auto& q : p) {
            q.resize(1 + rng() % 9);
            for (ll& x : q) x = rng() % MOD;
            want = brute(want, q, MOD);
        }
        CHECK(want == productOf(p, 0, p.size()));
    }
    {
        vector<vector<ll>> p(200000, vector<ll>{1, 1});
        auto c = productOf(p, 0, p.size());      // binomial coefficients
        ll want = 1;
        for (ll i = 0; i <= 200000; i++) {
            CHECK(c[i] == want);
            want = want * (200000 - i) % MOD * power(i + 1, MOD - 2) % MOD;
        }
    }
    int n = 1 << 19;
    vector<ll> a(n), b(n);
    for (ll& x : a) x = rng() % MOD;
    for (ll& x : b) x = rng() % MOD;
    ll x = rng() % MOD;
    auto ev = [&](const vector<ll>& p, ll m) {
        ll r = 0;
        for (int i = (int)p.size() - 1; i >= 0; i--) r = (r * x + p[i]) % m;
        return r;
    };
    double t = now();
    auto c = multiply(a, b);
    cerr << "mul " << now() - t << "\n";
    CHECK(now() - t < 3);
    CHECK(ev(a, MOD) * ev(b, MOD) % MOD == ev(c, MOD));
    ll m = 1000000007;
    t = now();
    c = multiplyAnyMod(a, b, m);
    cerr << "any " << now() - t << "\n";
    CHECK(now() - t < 6);
    CHECK(ev(a, m) * ev(b, m) % m == ev(c, m));
    // online: f = 1 + (sum g_j x^j) f, so f * (1 - g) = 1
    n = 1 << 18;
    vector<ll> one(n), g(b.begin(), b.begin() + n);
    one[0] = 1;
    t = now();
    auto f = solveOnline(one, g);
    cerr << "online " << now() - t << "\n";
    CHECK(now() - t < 6);
    vector<ll> neg(n);
    neg[0] = 1;
    for (int i = 1; i < n; i++) neg[i] = (MOD - g[i]) % MOD;
    auto id = multiply(f, neg);
    for (int i = 0; i < n; i++) CHECK(id[i] == (i == 0));
    vector<ll> cat(n);
    t = now();
    solveRelaxed(cat, cat, [&](int i, ll h) { cat[i] = i == 0 ? 1 : h; });
    cerr << "relaxed " << now() - t << "\n";
    CHECK(now() - t < 8);
    ll want = 1;
    for (ll i = 0; i < n; i++) {
        CHECK(cat[i] == want);
        want = want * (2 * (2 * i + 1) % MOD) % MOD * power(i + 2, MOD - 2) % MOD;
    }
}
