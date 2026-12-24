#include "sieves/trial_division.hpp"
#include "sieves/eratosthenes.hpp"
#include "sieves/linear_sieve.hpp"
#include "sieves/segmented_sieve.hpp"
#include "sieves/divisors.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

bool brute(ll n) {
    int c = 0;
    for (ll d = 1; d <= n; d++) c += n % d == 0;
    return c == 2;
}

int main() {
    mt19937_64 rng(1);
    const int N = 3000;
    vector<int> primes;
    vector<char> is(N + 1);
    auto lists = divisorLists(N);
    CHECK(divisorLists(0).size() == 1);
    LinearSieve ls(N);
    for (int n = 0; n <= N; n++) {
        is[n] = brute(n);
        if (is[n]) primes.push_back(n);
        CHECK(isPrimeSlow(n) == is[n]);
        if (n <= 600 || n % 97 == 0) {
            CHECK(primesUpTo(n) == primes);
            CHECK(LinearSieve(n).primes == primes);
        }
        if (n == 0) continue;
        vector<pair<int, int>> f;   // straight from the definition
        for (int p : primes) if (n % p == 0) {
            int e = 0;
            for (int m = n; m % p == 0; m /= p) e++;
            f.push_back({p, e});
        }
        auto s = factorise(n);
        auto q = ls.factorise(n);
        CHECK(q == f && s.size() == f.size());
        for (size_t i = 0; i < f.size(); i++) CHECK(s[i].first == f[i].first && s[i].second == f[i].second);
        if (n > 1) CHECK(ls.spf[n] == f[0].first);
        vector<int> d;
        for (int x = 1; x <= n; x++) if (n % x == 0) d.push_back(x);
        auto g = divisorsFrom(s);
        sort(g.begin(), g.end());
        CHECK(lists[n] == d && g == vector<ll>(d.begin(), d.end()));
    }
    for (int low = 0; low <= 130; low++) for (int high = low; high <= 260; high++) {
        auto v = segmentedSieve(low, high);
        for (int x = low; x <= high; x++) CHECK((bool)v[x - low] == (bool)is[x]);
    }
    for (int it = 0; it < 3000; it++) {
        int a = rng() % (N + 1), b = rng() % (N + 1);
        if (a > b) swap(a, b);
        auto v = segmentedSieve(a, b);
        for (int x = a; x <= b; x++) CHECK((bool)v[x - a] == (bool)is[x]);
    }
    for (int it = 0; it < 200; it++) {   // ends at or near squares of primes
        ll p = primes[rng() % primes.size()], hi = p * p + (ll)(rng() % 3) - 1, lo = max(0LL, hi - 50);
        auto v = segmentedSieve(lo, hi);
        for (ll x = lo; x <= hi; x++) CHECK((bool)v[x - lo] == isPrimeSlow(x));
    }
    // Big runs.
    auto big = primesUpTo(20000000);
    CHECK(big.size() == 1270607);
    LinearSieve bl(20000000);
    CHECK(bl.primes == big);
    for (int it = 0; it < 1000000; it++) {
        int x = rng() % 20000000 + 1;
        ll prod = 1;
        for (auto [p, e] : bl.factorise(x)) while (e--) prod *= p;
        CHECK(prod == x);
    }
    ll top = 1000000000000;
    auto seg = segmentedSieve(top - 1000000, top);
    for (ll x = top - 300; x <= top; x++) CHECK((bool)seg[x - (top - 1000000)] == isPrimeSlow(x));
    CHECK(divisorsFrom(factorise(963761198400)).size() == 6720);
    CHECK(divisorsFrom(factorise(735134400)).size() == 1344);
    CHECK(divisorLists(1000000)[720720].size() == 240);
    CHECK(factorise(999999999989)[0].first == 999999999989);
}
