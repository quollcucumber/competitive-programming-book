#include "modular-arithmetic/power.hpp"
#include "modular-arithmetic/inverse.hpp"
#include "modular-arithmetic/mint.hpp"
#include "modular-arithmetic/batch_inverse.hpp"
#include "modular-arithmetic/small_inverses.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

template <int P>
void smallField() {
    using M = ModInt<P>;
    for (int a = -3 * P; a <= 3 * P; a++) for (int b = -P; b <= P; b++) {
        auto r = [](ll x) { return (int)((x % P + P) % P); };
        CHECK((M(a) + M(b)).v == r(a + b));
        CHECK((M(a) - M(b)).v == r(a - b));
        CHECK((M(a) * M(b)).v == r(a * b));
        if (b % P) CHECK(M(a) / M(b) * M(b) == M(a));
    }
}

int main() {
    mt19937_64 rng(1);
    for (ll m = 1; m <= 60; m++) for (ll a = -60; a <= 60; a++) {
        ll want = 1 % m;
        for (ll e = 0; e <= 40; e++) {
            CHECK(powMod(a, e, m) == want);
            want = (want * a % m + m) % m;
        }
        ll inv = -1;
        for (ll x = m - 1; x >= 0; x--) if (((a * x - 1) % m) == 0) inv = x;
        CHECK(inverseMod(a, m) == inv);
    }
    for (int it = 0; it < 200000; it++) {
        ll m = rng() % 9000000000000000000 + 1, a = rng() % m, e = rng() % m, f = rng() % 1000;
        // Laws of exponents at full size.
        if (it < 20000) CHECK(mulMod(powMod(a, e, m), powMod(a, f, m), m) == powMod(a, e + f, m));
        ll i = inverseMod(a, m);
        if (__gcd(a, m) == 1) CHECK(i >= 0 && i < m && mulMod(a, i, m) == 1 % m);
        else CHECK(i == -1);
    }
    smallField<2>(); smallField<3>(); smallField<5>(); smallField<7>(); smallField<13>(); smallField<31>();
    for (int it = 0; it < 100000; it++) {
        ll a = rng() % 1000000007, b = rng() % 1000000007, e = rng() % 1000000000000000000;
        CHECK((mint(a) * mint(b)).v == a * b % 1000000007);
        CHECK(mint(a).pow(e).v == powMod(a, e, 1000000007));
        if (b) CHECK(mint(b).inverse().v == inverseMod(b, 1000000007));
    }
    CHECK(mint(LLONG_MIN).v == (LLONG_MIN % 1000000007 + 1000000007) % 1000000007);
    CHECK(mint(1) / mint(2) == mint(500000004));
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12;
        vector<mint> a(n);
        for (auto& x : a) x = rng() % 3 ? rng() % 1000000006 + 1 : rng() % 3 + 1;
        auto b = batchInverse(a);
        CHECK((int)b.size() == n);
        for (int i = 0; i < n; i++) CHECK(a[i] * b[i] == mint(1));
    }
    vector<mint> big(1000000);
    for (auto& x : big) x = rng() % 1000000006 + 1;
    auto bi = batchInverse(big);
    for (int i = 0; i < 1000000; i++) CHECK(big[i] * bi[i] == mint(1));
    for (ll p : {2, 3, 5, 7, 101, 997}) for (int n = 0; n < p; n++) {
        auto v = inversesUpTo(n, p);
        for (int i = 1; i <= n; i++) CHECK(v[i] > 0 && v[i] < p && v[i] * i % p == 1);
    }
    for (ll p : {998244353LL, 2147483647LL}) {
        auto v = inversesUpTo(3000000, p);
        for (int i = 1; i <= 3000000; i++) CHECK(v[i] * i % p == 1);
    }
}
