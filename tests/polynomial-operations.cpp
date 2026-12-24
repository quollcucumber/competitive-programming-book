#include "polynomial-operations/inverse.hpp"
#include "polynomial-operations/log_exp.hpp"
#include "polynomial-operations/sqrt_pow.hpp"
#include "polynomial-operations/division.hpp"
#include "polynomial-operations/multipoint.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(1);
Poly rnd(int n) { Poly a(n); for (ll& x : a) x = rng() % MOD; return a; }
Poly mulCut(const Poly& a, const Poly& b, int n) {
    Poly c(n);
    for (int i = 0; i < (int)a.size(); i++) for (int j = 0; j < (int)b.size() && i + j < n; j++)
        c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
    return c;
}
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int main() {
    for (int it = 0; it < 2500; it++) {
        int n = 1 + rng() % 40, len = 1 + rng() % 40;
        Poly a = rnd(len);
        if (it % 4 == 0) for (ll& x : a) x = rng() % 3;
        a[0] = 1 + rng() % (MOD - 1);
        // inverse by the direct recurrence
        Poly inv(n);
        ll i0 = power(a[0], MOD - 2);
        for (int i = 0; i < n; i++) {
            ll s = i == 0;
            for (int j = 1; j <= i && j < len; j++) s = (s + (MOD - a[j]) * inv[i - j]) % MOD;
            inv[i] = s * i0 % MOD;
        }
        CHECK(inv == inverse(a, n));
        // exp and log by their defining sums
        Poly z = a; z[0] = 0;
        Poly e(n), term(n); term[0] = 1;
        for (int k = 0; k <= n; k++) {
            for (int i = 0; i < n; i++) e[i] = (e[i] + term[i]) % MOD;
            term = mulCut(term, z, n);
            for (ll& x : term) x = x * power(k + 1, MOD - 2) % MOD;
        }
        CHECK(e == exponential(z, n));
        Poly u = a; u[0] = 1;
        Poly lg(n), pw(n); pw[0] = 1;
        for (int k = 1; k < n; k++) {            // ln(1 + z) = z - z^2/2 + ...
            pw = mulCut(pw, z, n);
            ll c = power(k, MOD - 2);
            if (k % 2 == 0) c = MOD - c;
            for (int i = 0; i < n; i++) lg[i] = (lg[i] + c * pw[i]) % MOD;
        }
        CHECK(lg == logarithm(u, n));
        Poly r = squareRoot(u, n), un = u; un.resize(n);
        CHECK(r[0] == 1 && mulCut(r, r, n) == un);
        // powers with leading zeros
        Poly p = a; int zeros = rng() % 4;
        for (int i = 0; i < min(zeros, len); i++) p[i] = 0;
        ll k = rng() % 7;
        Poly want(n); want[0] = 1;
        for (int i = 0; i < k; i++) want = mulCut(want, p, n);
        CHECK(want == powerSeries(p, k, n));
        ll big = rng() % (1LL << 60);            // huge exponent by repeated squaring
        Poly w2(n), sq = p; w2[0] = 1;
        for (ll q = big; q; q /= 2) { if (q & 1) w2 = mulCut(w2, sq, n); sq = mulCut(sq, sq, n); }
        CHECK(w2 == powerSeries(p, big, n));
        // division
        Poly f = rnd(rng() % 60), b = rnd(1 + rng() % 40);
        if (b.back() == 0) b.back() = 1;
        auto [q, rem] = divide(f, b);
        CHECK(rem.size() == b.size() - 1);
        int m = max(f.size(), b.size() + q.size());
        Poly back = mulCut(b, q, m), ff = f; ff.resize(m);
        for (size_t i = 0; i < rem.size(); i++) back[i] = (back[i] + rem[i]) % MOD;
        CHECK(back == ff);
        CHECK(q.size() == (f.size() >= b.size() ? f.size() - b.size() + 1 : 0));
    }
    for (int it = 0; it < 600; it++) {
        int n = rng() % (it < 500 ? 12 : 400), k = rng() % (it < 500 ? 12 : 400);
        Poly f = rnd(n); vector<ll> xs = rnd(k);
        if (it % 3 == 0) for (ll& x : xs) x = rng() % 5;
        ProductTree tree(xs);
        auto got = tree.evaluate(f);
        for (int i = 0; i < k; i++) {
            ll v = 0;
            for (int j = n - 1; j >= 0; j--) v = (v * xs[i] + f[j]) % MOD;
            CHECK(v == got[i]);
        }
        set<ll> distinct(xs.begin(), xs.end());
        xs.assign(distinct.begin(), distinct.end());
        shuffle(xs.begin(), xs.end(), rng);
        Poly g = rnd(xs.size());
        ProductTree tr(xs);
        CHECK(tr.interpolate(tr.evaluate(g)) == g);
    }
    int n = 500000;
    Poly a = rnd(n); a[0] = 1;
    double t = now();
    Poly g = inverse(a, n);
    cerr << "inv " << now() - t << "\n"; CHECK(now() - t < 3);
    Poly id = multiply(a, g);
    for (int i = 0; i < n; i++) CHECK(id[i] == (i == 0));
    t = now(); Poly l = logarithm(a, n); cerr << "log " << now() - t << "\n"; CHECK(now() - t < 4);
    t = now(); Poly e = exponential(l, n); cerr << "exp " << now() - t << "\n"; CHECK(now() - t < 10);
    CHECK(e == a);
    t = now(); Poly s = squareRoot(a, n); cerr << "sqrt " << now() - t << "\n"; CHECK(now() - t < 8);
    s = multiply(s, s); s.resize(n);
    CHECK(s == a);
    n = 1 << 16;
    Poly f = rnd(n); vector<ll> xs(n);
    for (int i = 0; i < n; i++) xs[i] = (i * 12345LL + 678) % MOD;
    t = now(); ProductTree tree(xs); auto ys = tree.evaluate(f);
    cerr << "multipoint " << now() - t << "\n"; CHECK(now() - t < 10);
    t = now(); CHECK(tree.interpolate(ys) == f); cerr << "interpolate " << now() - t << "\n";
}
