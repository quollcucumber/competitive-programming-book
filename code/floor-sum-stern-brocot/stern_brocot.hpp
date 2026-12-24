#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Frac { long long p, q; };              // p / q, and 1/0 stands for infinity

// good(x) is false for small x and true from some point on (it is monotone), and it is
// false at 0/1. Over fractions with p <= N and q <= N (N >= 1), returns
// {the largest with good = false, the smallest with good = true}.
// The second one is 1/0 if good is false everywhere.
template <class F> pair<Frac, Frac> searchFraction(F good, long long N) {
    Frac lo{0, 1}, hi{1, 0};
    auto fits = [&](const Frac& f) { return f.p <= N && f.q <= N; };
    // Moves x towards y as often as good(x + t*y) == want and it still fits.
    auto advance = [&](Frac& x, const Frac& y, bool want) {
        auto ok = [&](long long t) {
            Frac f{x.p + t * y.p, x.q + t * y.q};
            return fits(f) && good(f) == want;
        };
        long long t = 0, step = 1;
        while (ok(t + step)) { t += step; step *= 2; }          // gallop
        for (; step; step /= 2) if (ok(t + step)) t += step;    // then refine
        x = {x.p + t * y.p, x.q + t * y.q};
        return t > 0;
    };
    bool moved = true;
    while (moved) {
        moved = advance(lo, hi, false);       // go right
        moved |= advance(hi, lo, true);       // go left
    }
    return {lo, hi};
}
