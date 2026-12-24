#include "euler-totient/single_value.hpp"
#include "euler-totient/multiplicative_sieve.hpp"
#include "euler-totient/sum_over_divisors.hpp"
#include "euler-totient/tower.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

// Reference for towers: for the sequence a^0, a^1, ... mod m find the tail and the cycle by
// walking, then reduce the exponent. Returns the tower value mod m without using phi.
ll capped(const vector<ll>& a, size_t i) {
    if (i == a.size()) return 1;
    ll e = capped(a, i + 1), r = 1;
    for (ll k = 0; k < e && a[i] > 1 && r < 100000; k++) r *= a[i];
    return min(r, 100000LL);
}
ll slowTower(const vector<ll>& a, size_t i, ll m) {
    if (i == a.size()) return 1 % m;
    vector<ll> seen(m, -1), seq;
    ll v = 1 % m;
    while (seen[v] < 0) seen[v] = seq.size(), seq.push_back(v), v = v * a[i] % m;
    ll tail = seen[v], cyc = (ll)seq.size() - tail;
    ll e = capped(a, i + 1);
    if (e < tail) return seq[e];
    ll r = slowTower(a, i + 1, cyc);
    return seq[tail + ((r - tail) % cyc + cyc) % cyc];
}

int main() {
    mt19937_64 rng(1);
    const int N = 2000;
    MultiplicativeSieve s(N);
    vector<ll> ph(N + 1), id(N + 1), one(N + 1, 1);
    for (int n = 1; n <= N; n++) {
        ll t = 0, sg = 0, p = 0, g = 0, viaPhi = 0;
        for (int d = 1; d <= n; d++) {
            if (n % d == 0) t++, sg += d, viaPhi += (ll)d * totient(n / d);
            p += __gcd(d, n) == 1;
            g += __gcd(d, n);
        }
        CHECK(countDivisors(n) == t && s.tau[n] == t);
        CHECK(sumDivisors(n) == sg && s.sigma[n] == sg);
        CHECK(totient(n) == p && s.phi[n] == p);
        CHECK(g == viaPhi);
        ph[n] = p, id[n] = n;
        MultiplicativeSieve u(n);
        CHECK(u.phi[n] == p && u.tau[n] == t && u.sigma[n] == sg);
    }
    CHECK(sumOverDivisors(ph) == id);
    CHECK(undoSumOverDivisors(id) == ph);
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 60;
        vector<ll> f(n + 1), F(n + 1);
        for (int i = 1; i <= n; i++) f[i] = (ll)(rng() % 2001) - 1000;
        for (int i = 1; i <= n; i++) for (int d = 1; d <= i; d++) if (i % d == 0) F[i] += f[d];
        CHECK(sumOverDivisors(f) == F && undoSumOverDivisors(F) == f);
    }
    MultiplicativeSieve big(5000000);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 5000000 + 1;
        CHECK(big.phi[n] == totient(n) && big.tau[n] == countDivisors(n) && big.sigma[n] == sumDivisors(n));
    }
    // The exponent theorem itself, every small case.
    for (ll m = 1; m <= 80; m++) for (ll a = 0; a <= 80; a++) {
        ll f = totient(m);
        for (ll e = f; e <= 3 * f + 5; e++) CHECK(powMod(a, e, m) == powMod(a, e % f + f, m));
    }
    for (int it = 0; it < 200000; it++) {
        int n = rng() % 5 + 1;
        vector<ll> a(n);
        for (auto& x : a) x = rng() % (rng() % 2 ? 4 : 12) + 1;
        ll m = rng() % (rng() % 2 ? 40 : 1000) + 1;
        CHECK(towerMod(a, m) == slowTower(a, 0, m));
    }
    CHECK(towerMod({1000000000000000000}, 7) == 1000000000000000000 % 7);
    for (int it = 0; it < 40; it++) {
        vector<ll> a(100000);
        for (auto& x : a) x = rng() % 1000000000000000000 + 1;
        ll m = 1000000000000 - rng() % 1000;
        ll r = towerMod(a, m);
        CHECK(r >= 0 && r < m);
    }
}
