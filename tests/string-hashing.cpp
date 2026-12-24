#include "string-hashing/mod61.hpp"
#include "string-hashing/string_hash.hpp"
#include "string-hashing/rabin_karp.hpp"
#include "string-hashing/lcp.hpp"
#include "string-hashing/hash2d.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    for (int it = 0; it < 1000000; it++) {
        ull a = (((ull)rng() << 32) | rng()) % MOD, b = (((ull)rng() << 32) | rng()) % MOD;
        if (it % 5 == 0) a = MOD - 1 - rng() % 3;
        if (it % 7 == 0) b = rng() % 2 ? MOD - 1 - rng() % 3 : rng() % 3;
        CHECK(mulMod(a, b) == (ull)((__uint128_t)a * b % MOD));
        CHECK(addMod(a, b) == (ull)(((__uint128_t)a + b) % MOD));
        CHECK(subMod(a, b) == (ull)(((__uint128_t)a + MOD - b) % MOD));
    }
    for (int it = 0; it < 6000; it++) {
        int k = 1 + rng() % 3;
        string s = rnd(rng() % 10, k), t = rnd(rng() % 10, k), p = rnd(1 + rng() % 3, k);
        int n = s.size(), m = t.size();
        StringHash hs(s), ht(t);
        vector<int> want;
        for (int i = 0; i + p.size() <= s.size(); i++)
            if (s.substr(i, p.size()) == p) want.push_back(i);
        CHECK(findByHash(s, p) == want);
        for (int i = 0; i <= n; i++) for (int ie = i; ie <= n; ie++) {
            int j = rng() % (m + 1), je = j + rng() % (m - j + 1);
            string a = s.substr(i, ie - i), b = t.substr(j, je - j);
            CHECK((hs.get(i, ie) == ht.get(j, je)) == (a == b));
            int len = 0;
            while (len < (int)min(a.size(), b.size()) && a[len] == b[len]) len++;
            CHECK(lcp(hs, i, ie, ht, j, je) == len);
            int q = rng() % (n + 1), qe = q + rng() % (n - q + 1);
            CHECK(substringLess(s, hs, i, ie, q, qe) == (a < s.substr(q, qe - q)));
        }
    }
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 5, m = 1 + rng() % 5;
        vector<string> g(n);
        for (auto& r : g) r = rnd(m, 2);
        GridHash h(g);
        for (int rep = 0; rep < 60; rep++) {
            int H = rng() % (n + 1), W = rng() % (m + 1);
            int a = rng() % (n - H + 1), b = rng() % (n - H + 1);
            int c = rng() % (m - W + 1), d = rng() % (m - W + 1);
            bool same = true;
            for (int i = 0; i < H; i++) same &= g[a + i].substr(c, W) == g[b + i].substr(d, W);
            CHECK((h.get(a, c, a + H, c + W) == h.get(b, d, b + H, d + W)) == same);
        }
    }
    // The Thue-Morse pair of length 1024 collides for every odd base modulo 2^64.
    string x(1024, 'a'), y(1024, 'a');
    for (int i = 0; i < 1024; i++) (__builtin_popcount(i) % 2 ? x : y)[i] = 'b';
    for (int it = 0; it < 2000; it++) {
        ull B = ((ull)rng() << 32) | rng() | 1, hx = 0, hy = 0;
        for (int i = 0; i < 1024; i++) hx = hx * B + x[i], hy = hy * B + y[i];
        CHECK(hx == hy);
    }
    CHECK(StringHash(x).get(0, 1024) != StringHash(y).get(0, 1024));
    // numbers in the worked example
    {
        int d[] = {2, 7, 1, 8, 2, 7}, H = 0, want[] = {2, 27, 69, 92, 13, 36};
        for (int i = 0; i < 6; i++) CHECK((H = (H * 10 + d[i]) % 101) == want[i]);
        CHECK(((36 - 92 * 100) % 101 + 101) % 101 == 27);
        string s = "abcabcab";
        StringHash h(s);
        CHECK(lcp(h, 0, 8, h, 3, 8) == 5);
    }
    double t0 = now();
    string big(1000000, 'a');
    StringHash hb(big);
    long long total = 0;
    for (int i = 0; i < 200000; i++) total += lcp(hb, i, 1000000, hb, i + 1, 1000000);
    CHECK(total == 200000LL * 999999 - 199999LL * 100000);
    CHECK((int)findByHash(big, string(1000, 'a')).size() == 999001);
    vector<string> g(1000, string(1000, 'z'));
    GridHash gh(g);
    CHECK(gh.get(0, 0, 500, 500) == gh.get(500, 500, 1000, 1000));
    CHECK(now() - t0 < 4);
}
