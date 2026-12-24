#include "lagrange-interpolation/general.hpp"
#include "lagrange-interpolation/coefficients.hpp"
#include "lagrange-interpolation/consecutive.hpp"
#include "lagrange-interpolation/power_sum.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int main() {
    mt19937_64 rng(1);
    auto eval = [](const vector<ll>& f, ll x) {
        ll r = 0;
        for (int i = (int)f.size() - 1; i >= 0; i--) r = (r * (x % MOD) + f[i]) % MOD;
        return r;
    };
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 12;
        vector<ll> f(n);
        for (ll& x : f) x = it % 5 ? rng() % MOD : MOD - 1 - rng() % 2;
        set<ll> s;
        while ((int)s.size() < n) s.insert(it % 2 ? rng() % MOD : rng() % 20);
        vector<ll> xs(s.begin(), s.end()), ys;
        shuffle(xs.begin(), xs.end(), rng);
        for (ll x : xs) ys.push_back(eval(f, x));
        ll x = it % 2 ? rng() % MOD : rng() % 20;
        CHECK(evaluateThrough(xs, ys, x) == eval(f, x));
        CHECK(coefficientsThrough(xs, ys) == f);
        if (n) {
            vector<ll> zs;
            for (int i = 0; i < n; i++) zs.push_back(eval(f, i));
            ll big = it % 3 ? rng() % 25 : rng() % 1000000000000000000LL;
            CHECK(evaluateConsecutive(zs, big) == eval(f, big));
        }
    }
    for (int k = 0; k <= 40; k++) {
        ll s = 0;
        for (int n = 0; n <= 120; n++) {
            if (n) s = (s + power(n, k)) % MOD;
            CHECK(powerSum(n, k) == s);
        }
    }
    // n >= MOD: a full block of MOD consecutive values repeats
    CHECK(powerSum(1000000000000000000LL, 1) == (__int128)1000000000000000000LL * (1000000000000000001LL) / 2 % MOD);
    auto now = [] { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); };
    double t = now();
    ll s = 0;
    for (int i = 1; i <= 3000000; i++) s = (s + power(i, 1000000)) % MOD;
    cerr << "slow " << now() - t << "\n";
    t = now();
    CHECK(powerSum(3000000, 1000000) == s);
    cerr << "fast " << now() - t << "\n";
    CHECK(now() - t < 1);
}
