#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "floor-sum-stern-brocot/stern_brocot.hpp"

// Continued fraction of p / q, for p >= 0 and q >= 1.
vector<long long> toCF(long long p, long long q) {
    vector<long long> a;
    while (q) {
        a.push_back(p / q);
        p %= q;
        swap(p, q);
    }
    return a;
}

// All convergents of [a0; a1, a2, ...], in order. They must fit in a long long.
vector<Frac> convergents(const vector<long long>& a) {
    vector<Frac> c;
    Frac before{0, 1}, last{1, 0};
    for (long long t : a) {
        Frac next{t * last.p + before.p, t * last.q + before.q};
        before = last;
        last = next;
        c.push_back(next);
    }
    return c;
}

// The fraction nearest to p / q among those with denominator <= N (N >= 1).
// p >= 0, 1 <= q <= 1e9, p <= 1e9, N <= 1e9. On a tie, the smaller denominator.
Frac bestApproximation(long long p, long long q, long long N) {
    Frac before{0, 1}, last{1, 0};
    long long P = p, Q = q;
    while (Q) {
        long long t = P / Q;
        if (last.q && t > (N - before.q) / last.q) {
            t = (N - before.q) / last.q;      // the next convergent is too big
            Frac part{t * last.p + before.p, t * last.q + before.q};
            // compare |p/q - last| with |p/q - part|, multiplied by q * last.q * part.q
            __int128 dl = (__int128)llabs(p * last.q - q * last.p) * part.q;
            __int128 dp = (__int128)llabs(p * part.q - q * part.p) * last.q;
            if (dl != dp) return dl < dp ? last : part;
            return last.q <= part.q ? last : part;
        }
        Frac next{t * last.p + before.p, t * last.q + before.q};
        before = last;
        last = next;
        P %= Q;
        swap(P, Q);
    }
    return last;                              // p / q itself, in lowest terms
}
