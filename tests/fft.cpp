#include "fft/recursive.hpp"
#include "fft/fft.hpp"
#include "fft/multiply.hpp"
#include "fft/multiply_mod.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;
vector<ll> brute(const vector<ll>& a, const vector<ll>& b, ll m) {
    if (a.empty() || b.empty()) return {};
    vector<ll> c(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++) {
        c[i + j] += a[i] * b[j];
        if (m) c[i + j] %= m;
    }
    return c;
}
int main() {
    mt19937_64 rng(1);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 20, k = rng() % 20;
        ll lim = it % 3 == 0 ? 1 : it % 3 == 1 ? 10 : 1000000;
        vector<ll> a(n), b(k);
        for (ll& x : a) x = (ll)(rng() % (2 * lim + 1)) - lim;
        for (ll& x : b) x = (ll)(rng() % (2 * lim + 1)) - lim;
        auto want = brute(a, b, 0);
        CHECK(want == multiplyRecursive(a, b));
        CHECK(want == multiply(a, b));
        ll m = it % 2 ? 1000000007 : 1 + rng() % (1 << 30);
        for (ll& x : a) x = it % 5 ? (ll)(rng() % m) : m - 1;
        for (ll& x : b) x = it % 5 ? (ll)(rng() % m) : m - 1;
        CHECK(brute(a, b, m) == multiplyMod(a, b, m));
    }
    for (int lg = 0; lg <= 6; lg++) {            // transform against its definition
        int n = 1 << lg;
        vector<cd> a(n);
        for (cd& x : a) x = cd(rng() % 100, rng() % 100);
        auto y = a, z = fftRecursive(a);
        fft(y);
        for (int k = 0; k < n; k++) {
            cd s = 0;
            for (int j = 0; j < n; j++) s += a[j] * polar(1.0, 2 * acos(-1.0) * j * k / n);
            CHECK(abs(s - y[k]) < 1e-7 && abs(s - z[k]) < 1e-7);
        }
        fft(y, true);
        for (int k = 0; k < n; k++) CHECK(abs(y[k] - a[k]) < 1e-9);
    }
    int n = 1 << 19;                             // big, checked by a closed form
    vector<ll> a(n, 1000), b(n, 999);
    auto t0 = chrono::steady_clock::now();
    auto c = multiply(a, b);
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < 2 * n - 1; i++) CHECK(c[i] == 999000LL * min(i + 1, 2 * n - 1 - i));
    ll m = 1000000007;
    fill(a.begin(), a.end(), m - 1); fill(b.begin(), b.end(), m - 2);
    auto t2 = chrono::steady_clock::now();
    c = multiplyMod(a, b, m);
    auto t3 = chrono::steady_clock::now();
    for (int i = 0; i < 2 * n - 1; i++) CHECK(c[i] == 2LL * min(i + 1, 2 * n - 1 - i) % m);
    ll worst = 16383LL * 32768 + 16383;          // both halves as large as they get
    fill(a.begin(), a.end(), worst); fill(b.begin(), b.end(), worst);
    c = multiplyMod(a, b, 1 << 30);
    ll sq = worst * worst % (1 << 30);
    for (int i = 0; i < 2 * n - 1; i++) CHECK(c[i] == sq * min(i + 1, 2 * n - 1 - i) % (1 << 30));
    // random big inputs, checked at a random point modulo m
    for (ll& x : a) x = rng() % m;
    for (ll& x : b) x = rng() % m;
    c = multiplyMod(a, b, m);
    ll x = rng() % m;
    auto ev = [&](const vector<ll>& p) {
        ll r = 0;
        for (int i = (int)p.size() - 1; i >= 0; i--) r = (r * x + p[i]) % m;
        return r;
    };
    CHECK(ev(a) * ev(b) % m == ev(c));
    double s1 = chrono::duration<double>(t1 - t0).count(), s2 = chrono::duration<double>(t3 - t2).count();
    cerr << "big: " << s1 << " " << s2 << "\n";
    CHECK(s1 < 3 && s2 < 6);
}
