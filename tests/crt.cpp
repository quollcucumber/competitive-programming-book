#include "crt/merge.hpp"
#include "crt/garner.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

int main() {
    mt19937_64 rng(1);
    for (ll m1 = 1; m1 <= 24; m1++) for (ll m2 = 1; m2 <= 24; m2++)
        for (ll a = 0; a < m1; a++) for (ll b = 0; b < m2; b++) {
            ll l = m1 / __gcd(m1, m2) * m2, x = 0;
            while (x < l && (x % m1 != a || x % m2 != b)) x++;
            Congruence c = mergeTwo({a, m1}, {b, m2});
            if (x == l) CHECK(c.m == 0);
            else CHECK(c.r == x && c.m == l);
        }
    CHECK(mergeAll({}).m == 1 && mergeAll({}).r == 0);
    for (int it = 0; it < 30000; it++) {
        int k = rng() % 5;
        ll secret = rng() % 5000, l = 1;
        vector<Congruence> s(k);
        for (auto& c : s) {
            c.m = rng() % 12 + 1;
            c.r = rng() % 4 ? secret % c.m : rng() % c.m;
            l = l / __gcd(l, c.m) * c.m;
        }
        ll x = 0;
        for (; x < l; x++) {
            bool ok = true;
            for (auto& c : s) ok &= x % c.m == c.r;
            if (ok) break;
        }
        bool pairs = true;   // the pairwise criterion proved in the chapter
        for (auto& c : s) for (auto& d : s) pairs &= (c.r - d.r) % __gcd(c.m, d.m) == 0;
        CHECK(pairs == (x < l));
        Congruence c = mergeAll(s);
        if (x == l) CHECK(c.m == 0);
        else CHECK(c.r == x && c.m == l);
    }
    for (int it = 0; it < 300000; it++) {
        ll g = rng() % 3000 + 1, m1 = g * (rng() % 1000000 + 1), m2 = g * (rng() % 1000000 + 1);
        ll l = m1 / __gcd(m1, m2) * m2, x = rng() % l;
        Congruence c = mergeTwo({x % m1, m1}, {x % m2, m2});
        CHECK(c.r == x && c.m == l);
    }
    for (int it = 0; it < 100000; it++) {   // one huge modulus, lcm close to the limit
        ll m2 = rng() % 1000 + 1, m1 = 8900000000000000000 / m2 - rng() % 100;
        ll l = m1 / __gcd(m1, m2) * m2, x = rng() % l;
        Congruence c = mergeTwo({x % m1, m1}, {x % m2, m2});
        CHECK(c.r == x && c.m == l);
        c = mergeTwo({x % m2, m2}, {x % m1, m1});
        CHECK(c.r == x && c.m == l);
    }
    for (int it = 0; it < 60000; it++) {
        int k = rng() % 6;
        vector<ll> m, r, d;
        ll prod = 1;
        while ((int)m.size() < k) {
            ll c = rng() % 40 + 2;
            if (__gcd(c, prod) == 1) m.push_back(c), prod *= c;
            else if (rng() % 50 == 0) break;
        }
        ll x = rng() % prod;
        for (ll c : m) r.push_back(x % c);
        d = garnerDigits(r, m);
        ll y = 0, w = 1;
        for (size_t i = 0; i < m.size(); i++) {
            CHECK(0 <= d[i] && d[i] < m[i]);
            y += d[i] * w, w *= m[i];
        }
        CHECK(y == x);
        ll t = rng() % 2000000000 + 1;
        CHECK(digitsMod(d, m, t) == x % t);
    }
    // Two primes near 2^31 (product still fits), then three NTT primes against __int128.
    for (int it = 0; it < 100000; it++) {
        vector<ll> m = {2147483647, 2147483629}, p3 = {998244353, 167772161, 469762049};
        ll x = rng() % (m[0] * m[1]), t = rng() % 2147483647 + 1;
        CHECK(digitsMod(garnerDigits({x % m[0], x % m[1]}, m), m, t) == x % t);
        __int128 z = ((__int128)rng() << 64 | rng()) % ((__int128)p3[0] * p3[1] * p3[2]);
        if (z < 0) z = -z;
        CHECK(digitsMod(garnerDigits({(ll)(z % p3[0]), (ll)(z % p3[1]), (ll)(z % p3[2])}, p3), p3, t) == (ll)(z % t));
    }
    // 2000 different primes at once.
    vector<ll> m, r;
    for (ll q = 1000000007; (int)m.size() < 2000; q += 2) {
        bool prime = true;
        for (ll d = 3; d * d <= q; d += 2) if (q % d == 0) { prime = false; break; }
        if (prime) m.push_back(q);
    }
    for (ll q : m) r.push_back(rng() % q);
    auto d = garnerDigits(r, m);
    for (int i = 0; i < 2000; i++) CHECK(digitsMod(d, m, m[i]) == r[i]);
}
