#include "bitset-tricks/bits.hpp"
#include "bitset-tricks/subset_sums.hpp"
#include "bitset-tricks/dominance.hpp"
#include "bitset-tricks/four_russians.hpp"
#include "bitset-tricks/bit_lcs.hpp"
#include "bitset-tricks/fast_loops.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
mt19937 rng(3);
int slowLcs(const string& a, const string& b) {
    vector<int> d(b.size() + 1, 0);
    for (char c : a) {
        int diag = 0;
        for (size_t j = 1; j <= b.size(); j++) { int old = d[j]; d[j] = c == b[j - 1] ? diag + 1 : max(d[j], d[j - 1]); diag = old; }
    }
    return d.back();
}
int main() {
    for (int it = 0; it < 20000; it++) {
        int n = it % 3 ? rng() % 260 + 1 : (rng() % 4 + 1) * 64;
        Bits b(n);
        vector<char> v(n, 0);
        for (int k = rng() % 8; k > 0; k--) { int i = rng() % n; b.set(i); v[i] = 1; }
        for (int k = 0; k < 4; k++) {
            int s = rng() % 3 ? rng() % (n + 70) : rng() % 5 * 64;
            b.orShift(s);
            auto o = v;
            for (int i = 0; i + s < n; i++) if (o[i]) v[i + s] = 1;
            CHECK(b.count() == count(v.begin(), v.end(), 1));
            int i = rng() % (n + 1);
            CHECK(b.next(i) == find(v.begin() + i, v.end(), 1) - v.begin());
        }
        for (int i = 0; i < n; i++) CHECK(b.test(i) == bool(v[i]));
    }
    { Bits e(0); e.orShift(5); CHECK(e.count() == 0 && e.next(0) == 0); }
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 9, limit = rng() % 300;
        vector<int> a(n);
        for (int& x : a) x = it % 50 ? rng() % 60 : INT_MAX;
        vector<char> want(limit + 1, 0);
        for (int S = 0; S < 1 << n; S++) {
            long long s = 0;
            for (int i = 0; i < n; i++) if (S >> i & 1) s += a[i];
            if (s <= limit) want[s] = 1;
        }
        CHECK(subsetSums(a, limit) == want);
    }
    {
        vector<int> a(2000);
        for (int& x : a) x = rng() % 1000 + 1;
        double t = now();
        auto r = subsetSums(a, 1000000);
        cerr << "subset sums " << now() - t << "\n";
        Bits b(1000001);
        b.set(0);
        t = now();
        for (int x : a) b.orShift(x);
        cerr << "own shift " << now() - t << "\n";
        for (int i = 0; i <= 1000000; i++) CHECK(bool(r[i]) == b.test(i));
    }
    for (int it = 0; it < 5000; it++) {
        int n = it % 100 ? rng() % 12 : rng() % 200, d = rng() % 5 + 1, big = rng() % 9 == 0;
        vector<vector<int>> p(n, vector<int>(d));
        for (auto& x : p) for (int& y : x) y = big ? (rng() % 2 ? INT_MAX : INT_MIN) : int(rng() % 4);
        auto r = countDominatedAll(p);
        for (int i = 0; i < n; i++) {
            int c = 0;
            for (int j = 0; j < n; j++) if (j != i) {
                bool ok = true;
                for (int k = 0; k < d; k++) ok &= p[j][k] <= p[i][k];
                c += ok;
            }
            CHECK(c == r[i]);
        }
    }
    {
        int n = 40000;
        vector<vector<int>> p(n, vector<int>(5));
        for (auto& x : p) for (int& y : x) y = rng() % n;
        double t = now();
        auto r = countDominatedAll(p);
        cerr << "5 dims " << now() - t << "\n";
        for (int i = 4090; i < 4100; i++) {   // across two groups
            int c = -1;
            for (auto& q : p) { bool ok = true; for (int k = 0; k < 5; k++) ok &= q[k] <= p[i][k]; c += ok; }
            CHECK(c == r[i]);
        }
    }
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 21, den = rng() % 6 + 1;
        vector<bitset<64>> a(n), b(n);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) a[i][j] = rng() % den == 0, b[i][j] = rng() % den == 0;
        auto c = booleanProduct(a, b);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            bool want = false;
            for (int k = 0; k < n; k++) want |= a[i][k] && b[k][j];
            CHECK(c[i][j] == want);
        }
    }
    {
        const int N = 4000;
        vector<bitset<N>> a(N), b(N), c(N);
        for (auto& r : a) for (int j = 0; j < N; j++) r[j] = rng() % 2;
        for (auto& r : b) for (int j = 0; j < N; j++) r[j] = rng() % 5000 == 0;
        double t = now();
        auto fast = booleanProduct(a, b);
        cerr << "four Russians " << now() - t << "\n";
        t = now();
        for (int i = 0; i < N; i++) for (int k = 0; k < N; k++) if (a[i][k]) c[i] |= b[k];
        cerr << "plain bitset " << now() - t << "\n";
        CHECK(fast == c);
    }
    CHECK(bitLcs("BD", "ABCD") == 2 && bitLcs("", "") == 0 && bitLcs("a", "") == 0 && bitLcs("", "a") == 0);
    for (int it = 0; it < 30000; it++) {
        int n = rng() % 10, m = it % 3 ? rng() % 10 : rng() % 200, k = rng() % 4 + 1;
        string a(n, 0), b(m, 0);
        for (char& c : a) c = char(255 - rng() % k);
        for (char& c : b) c = char(255 - rng() % k);
        CHECK(bitLcs(a, b) == slowLcs(a, b));
        CHECK(bitLcs(b, a) == slowLcs(a, b));
    }
    {
        string a(100000, 0), b(100000, 0);
        for (char& c : a) c = 'a' + rng() % 4;
        for (char& c : b) c = 'a' + rng() % 4;
        double t = now();
        int r = bitLcs(a, b);
        cerr << "lcs " << r << " " << now() - t << "\n";
        CHECK(r == bitLcs(b, a));
        a.resize(20000), b.resize(20000);
        t = now();
        int s = slowLcs(a, b);
        cerr << "slow lcs 20000: " << now() - t << "\n";
        CHECK(s == bitLcs(a, b));
    }
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 40;
        vector<int> a(n);
        for (int& x : a) x = int(rng());
        int x = rng() % 5 ? int(rng()) : (rng() % 2 ? INT_MAX : INT_MIN), c = 0;
        for (int y : a) c += y < x;
        CHECK(countSmaller(a.data(), n, x) == c);
        n %= 9;
        vector<unsigned> p(n * n), q(n * n), r(n * n), want(n * n, 0);
        for (auto* v : {&p, &q}) for (auto& y : *v) y = rng();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) want[i * n + j] += p[i * n + k] * q[k * n + j];
        multiply(p.data(), q.data(), r.data(), n);
        CHECK(r == want);
    }
    {
        int n = 1000;
        vector<unsigned> a(n * n), b(n * n), c(n * n), d(n * n);
        for (auto* v : {&a, &b}) for (auto& x : *v) x = rng();
        double t = now();
        multiply(a.data(), b.data(), c.data(), n);
        cerr << "i k j avx2 " << now() - t << "\n";
        t = now();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            unsigned s = 0;
            for (int k = 0; k < n; k++) s += a[i * n + k] * b[k * n + j];
            d[i * n + j] = s;
        }
        cerr << "i j k " << now() - t << "\n";
        CHECK(c == d);
        fill(d.begin(), d.end(), 0);
        t = now();
        for (int i = 0; i < n; i++) for (int k = 0; k < n; k++) for (int j = 0; j < n; j++) d[i * n + j] += a[i * n + k] * b[k * n + j];
        cerr << "i k j " << now() - t << "\n";
        CHECK(c == d);
    }
}
