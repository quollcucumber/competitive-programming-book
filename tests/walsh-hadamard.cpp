#include "walsh-hadamard/transforms.hpp"
#include "walsh-hadamard/convolve.hpp"
#include "walsh-hadamard/subset.hpp"
#include "walsh-hadamard/set_exp.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int main() {
    mt19937_64 rng(1);
    for (int it = 0; it < 5000; it++) {
        int m = rng() % 6, n = 1 << m;
        vector<ll> a(n), b(n), X(n), O(n), A(n), S(n), E(n);
        ll lim = it % 3 == 0 ? 3 : MOD;
        for (ll& x : a) x = it % 7 ? rng() % lim : MOD - 1;
        for (ll& x : b) x = it % 7 ? rng() % lim : MOD - 1;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            ll p = a[i] * b[j] % MOD;
            addTo(X[i ^ j], p); addTo(O[i | j], p); addTo(A[i & j], p);
            if (!(i & j)) addTo(S[i | j], p);
        }
        CHECK(X == xorConvolve(a, b));
        CHECK(O == orConvolve(a, b));
        CHECK(A == andConvolve(a, b));
        CHECK(S == subsetConvolve(a, b));
        auto t = a;
        xorTransform(t);
        for (int k = 0; k < n; k++) {
            ll s = 0;
            for (int i = 0; i < n; i++) s += __builtin_popcount(i & k) % 2 ? MOD - a[i] : a[i];
            CHECK(s % MOD == t[k]);
        }
        // partitions by explicit recursion over blocks
        function<void(int, vector<int>&, int)> rec = [&](int i, vector<int>& blocks, int full) {
            if (i == m) {
                ll p = 1;
                for (int B : blocks) p = p * a[B] % MOD;
                addTo(E[full], p);
                return;
            }
            rec(i + 1, blocks, full);            // element i not in S
            for (size_t j = 0; j < blocks.size(); j++) {
                blocks[j] |= 1 << i;
                rec(i + 1, blocks, full | 1 << i);
                blocks[j] ^= 1 << i;
            }
            blocks.push_back(1 << i);
            rec(i + 1, blocks, full | 1 << i);
            blocks.pop_back();
        };
        vector<int> blocks;
        rec(0, blocks, 0);
        CHECK(E == setExp(a));
    }
    int n = 1 << 20;
    vector<ll> a(n), b(n);
    for (ll& x : a) x = rng() % MOD;
    for (ll& x : b) x = rng() % MOD;
    auto now = [] { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); };
    auto sum = [&](const vector<ll>& v) { ll s = 0; for (ll x : v) s += x; return s % MOD; };
    double t = now();
    auto c = xorConvolve(a, b);
    cerr << "xor " << now() - t << "\n";
    CHECK(now() - t < 2);
    CHECK(sum(a) * sum(b) % MOD == sum(c));
    t = now();
    c = subsetConvolve(a, b);
    cerr << "subset " << now() - t << "\n";
    CHECK(now() - t < 8);
    for (int q = 0; q < 200; q++) {
        int S = rng() % n; ll s = 0;
        if (q == 0) S = n - 1;
        for (int T = S;; T = (T - 1) & S) { s = (s + a[T] * b[S ^ T]) % MOD; if (!T) break; }
        CHECK(s == c[S]);
    }
    vector<ll> ones(n, 1);
    t = now();
    auto e = setExp(ones);
    cerr << "exp " << now() - t << "\n";
    CHECK(e[(1 << 10) - 1] == 115975 && e[(1 << 5) - 1] == 52);   // Bell numbers
    CHECK(e[n - 1] == 51724158235372LL % MOD);
}
