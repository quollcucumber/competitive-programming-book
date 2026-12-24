#include "floor-sum-stern-brocot/floor_sum.hpp"
#include "floor-sum-stern-brocot/floor_monoid.hpp"
#include "floor-sum-stern-brocot/stern_brocot.hpp"
#include "floor-sum-stern-brocot/continued_fraction.hpp"
#include "floor-sum-stern-brocot/simplest_between.hpp"
#include "floor-sum-stern-brocot/pell.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

struct Word {                                          // checks the order of the moves
    string s;
    Word operator*(const Word& o) const { return {s + o.s}; }
};

int main() {
    mt19937_64 rng(6);
    for (int it = 0; it < 60000; it++) {
        long long n = rng() % 13, m = rng() % 12 + 1, a = rng() % 25, b = rng() % 25, s = 0;
        for (int i = 0; i < n; i++) s += (a * i + b) / m;
        CHECK(floorSum(n, m, a, b) == s);
        string w(b / m, 'U');
        long long y = b / m, sy = 0, sxy = 0, syy = 0;
        for (long long x = 1; x <= n; x++) {
            long long h = (a * x + b) / m;
            for (; y < h; y++) w += 'U';
            w += 'R';
            sy += h; sxy += x * h; syy += h * h;
        }
        CHECK(floorPath(n, m, a, b, Word{"U"}, Word{"R"}).s == w);
        PathSums p = floorPath(n, m, a, b, PathSums::up(), PathSums::right());
        CHECK(p.x == n && p.y == y && p.sy == sy && p.sxy == sxy && p.syy == syy);
    }
    for (int it = 0; it < 200; it++) {                 // larger, against direct sums
        const long long P = PathSums::P;
        long long n = rng() % 2000, m = rng() % 1000000000 + 1, a = rng() % 1000000000, b = rng() % 1000000000;
        long long s = 0, sxy = 0, syy = 0;
        for (long long x = 1; x <= n; x++) {
            long long h = (a * x + b) / m;
            s += h; sxy = (sxy + x * (h % P)) % P; syy = (syy + h % P * (h % P)) % P;
        }
        CHECK(floorSum(n + 1, m, a, b) - b / m == s);
        PathSums p = floorPath(n, m, a, b, PathSums::up(), PathSums::right());
        CHECK(p.sy == s % P && p.sxy == sxy && p.syy == syy);
    }
    for (int it = 0; it < 100000; it++) {
        long long m = 1000000000 - rng() % 1000, a = rng() % m, b = rng() % m, n = 1000000000;
        long long f = floorSum(n + 1, m, a, b) - b / m;
        if (it % 20 == 0) CHECK(floorPath(n, m, a, b, PathSums::up(), PathSums::right()).sy == f % PathSums::P);
    }

    auto less = [](Frac a, Frac b) { return (__int128)a.p * b.q < (__int128)b.p * a.q; };
    for (long long N = 1; N <= 14; N++) {
        vector<Frac> all;
        for (long long q = 1; q <= N; q++) for (long long p = 0; p <= N; p++) if (__gcd(p, q) == 1) all.push_back({p, q});
        sort(all.begin(), all.end(), less);
        for (long long q = 1; q <= 20; q++) for (long long p = 0; p <= 40; p++) for (int strict = 0; strict < 2; strict++) {
            if (!p && !strict) continue;
            auto good = [&](Frac f) { return strict ? f.p * q > p * f.q : f.p * q >= p * f.q; };
            Frac lo{0, 1}, hi{1, 0};
            for (auto f : all) if (!good(f)) lo = f;
            for (int i = (int)all.size() - 1; i >= 0; i--) if (good(all[i])) hi = all[i];
            auto [l, h] = searchFraction(good, N);
            CHECK(l.p == lo.p && l.q == lo.q && h.p == hi.p && h.q == hi.q);
        }
    }
    for (long long q = 1; q <= 40; q++) for (long long p = 0; p <= 90; p++) {
        auto c = convergents(toCF(p, q));
        long long g = __gcd(p, q);
        CHECK(c.back().p == p / g && c.back().q == q / g);
        for (size_t i = 1; i < c.size(); i++)
            CHECK(c[i].p * c[i - 1].q - c[i - 1].p * c[i].q == (i % 2 ? 1 : -1));
        for (long long N = 1; N <= 45; N++) {
            Frac f = bestApproximation(p, q, N), best{p / q, 1};
            for (long long d = 1; d <= N; d++) for (long long e = p * d / q; e <= p * d / q + 1; e++)
                if (llabs(e * q - p * d) * best.q < llabs(best.p * q - p * best.q) * d) best = {e, d};
            CHECK(f.q <= N && f.q == best.q);
            CHECK(llabs(f.p * q - p * f.q) == llabs(best.p * q - p * best.q));
        }
    }
    for (int it = 0; it < 20000; it++) {
        long long q = rng() % 30 + 1, s = rng() % 30 + 1, p = rng() % 60, r = rng() % 90;
        if (p * s >= r * q) continue;
        Frac f = simplestBetween({p, q}, {r, s}), want{0, 0};
        for (long long d = 1; !want.q; d++) { long long e = p * d / q + 1; if (e * s < r * d) want = {e, d}; }
        CHECK(f.p == want.p && f.q == want.q);
    }
    for (int D = 2; D <= 60; D++) {
        int r = (int)sqrt(D);
        if (r * r == D) continue;
        Frac f = pell(D);
        CHECK(f.p * f.p - D * f.q * f.q == 1);
        for (long long y = 1; y < min(f.q, 5000LL); y++) {
            long long v = D * y * y + 1, x = llround(sqrt((double)v));
            CHECK(x * x != v);
        }
    }
    CHECK(pell(61).p == 1766319049LL && pell(61).q == 226153980LL);
    for (int D = 62; D <= 100; D++) if (D != 64 && D != 81 && D != 100) {
        Frac f = pell(D);
        CHECK((__int128)f.p * f.p - (__int128)D * f.q * f.q == 1 && f.p < 1000000000000000000LL);
    }
    const long long N = 1000000000;                    // counts calls of the test
    long long calls = 0, worst = 0;
    for (int it = 0; it < 20000; it++) {
        long long p = rng() % N + 1, q = rng() % N + 1;
        if (it == 0) p = 1, q = N;
        if (it == 1) p = 701408733, q = 433494437;     // Fibonacci neighbours
        calls = 0;
        auto h = searchFraction([&](Frac f) { calls++; return (__int128)f.p * q >= (__int128)p * f.q; }, N).second;
        long long g = __gcd(p, q);
        CHECK(h.p == p / g && h.q == q / g);
        worst = max(worst, calls);
    }
    cout << "most predicate calls: " << worst << "\n";
}
