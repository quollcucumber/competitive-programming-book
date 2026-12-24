#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "floor-sum-stern-brocot/stern_brocot.hpp"

// Smallest x, y >= 1 with x^2 - D*y^2 = 1. D >= 2 must not be a perfect square, and
// the answer must stay below about 1e18 (true for all D <= 100, not for all larger D).
Frac pell(long long D) {
    long long root = (long long)sqrtl((long double)D);
    while (root * root > D) root--;
    while ((root + 1) * (root + 1) <= D) root++;
    long long m = 0, d = 1, a = root;         // the tail is (sqrt(D) + m) / d
    Frac before{1, 0}, last{a, 1};
    while ((__int128)last.p * last.p - (__int128)D * last.q * last.q != 1) {
        m = d * a - m;
        d = (D - m * m) / d;
        a = (root + m) / d;
        Frac next{a * last.p + before.p, a * last.q + before.q};
        before = last;
        last = next;
    }
    return last;
}
