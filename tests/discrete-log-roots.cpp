#include "discrete-log-roots/primitive_root.hpp"
#include "discrete-log-roots/bsgs.hpp"
#include "discrete-log-roots/kth_root.hpp"
#include "discrete-log-roots/tonelli_shanks.hpp"
#include "discrete-log-roots/cipolla.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    vector<int> primes;
    for (int m = 1; m <= 400; m++) {
        int phi = 0;
        for (int a = 1; a <= m; a++) phi += __gcd(a, m) == 1;
        if (m > 1 && phi == m - 1) primes.push_back(m);
        for (int a = 0; a < m; a++) if (__gcd(a, m) == 1) {
            int e = 1;
            long long x = a % m;
            while (x != 1 % m) { x = x * a % m; e++; }
            CHECK(orderOf(a, m, phi) == e);
        }
    }
    for (int p : primes) {
        long long g = primitiveRoot(p);
        CHECK(orderOf(g, p, p - 1) == p - 1);
        for (int h = 1; h < g; h++) CHECK(p == 2 || orderOf(h, p, p - 1) < p - 1);
    }
    for (int m = 1; m <= 70; m++) for (int a = 0; a < m + 2; a++) {
        vector<int> first(m, -1);
        long long x = 1 % m;
        for (int e = 0; e <= 2 * m; e++, x = x * a % m) if (first[x] < 0) first[x] = e;
        for (int b = 0; b < m; b++) CHECK(discreteLog(a, b, m) == first[b]);
        if (__gcd(a, m) == 1) for (int st = 0; st < m; st++) {
            int b = (a * 7 + st * 3) % m, want = -1;
            long long y = st;
            for (int e = 0; e < m && want < 0; e++, y = y * a % m) if (y == b) want = e;
            CHECK(bsgs(a, b, m, st) == want);
        }
    }
    for (int p : primes) {
        for (int a = 0; a < p; a++) {
            bool sq = false;
            for (int r = 0; r < p; r++) sq |= r * r % p == a;
            long long t = sqrtTonelli(a, p), c = sqrtCipolla(a, p);
            CHECK(sq == (t >= 0) && sq == (c >= 0));
            if (sq) CHECK(t < p && c < p && t * t % p == a && c * c % p == a);
        }
        if (p < 80) for (int k = 1; k <= 2 * p + 1; k++) {
            vector<vector<long long>> want(p);
            for (int x = 0; x < p; x++) want[powMod(x, k, p)].push_back(x);
            for (int a = 0; a < p; a++) CHECK(kthRoots(k, a, p) == want[a]);
        }
    }
    mt19937_64 rng(3);
    for (long long p : {998244353LL, 1000000007LL, 1000000009LL, 999999999999999989LL,
                        4179340454199820289LL})       // the last is 29 * 2^57 + 1
        for (int it = 0; it < 2000; it++) {
            long long x = rng() % p, a = (__int128)x * x % p;
            long long t = sqrtTonelli(a, p), c = sqrtCipolla(a, p);
            CHECK((t == x || t == p - x || (x == 0 && t == 0)));
            CHECK((c == x || c == p - x || (x == 0 && c == 0)));
        }
    for (int it = 0; it < 60; it++) {
        long long p = 1000000007, x = rng() % (p - 1), b = powMod(5, x, p);
        CHECK(discreteLog(5, b, p) == x);
        long long k = rng() % 1000 + 1, a = powMod(rng() % p, k, p);
        auto r = kthRoots(k, a, p);
        CHECK(!r.empty() && (a == 0 || (long long)r.size() == __gcd(k, p - 1)));
        for (long long v : r) CHECK(powMod(v, k, p) == a);
    }
    long long P = 1000000000039LL, x = 987654321987LL, g = primitiveRoot(P);
    CHECK(discreteLog(g, powMod(g, x, P), P) == x);
}
