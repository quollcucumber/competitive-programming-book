#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "combinatorics/binomial.hpp"

// Sequences with `up` steps +1 and `down` steps -1 that start at height `start` >= 0
// and never go below 0. Needs a table up to up + down.
long long staysNonNegative(const Binomial& B, int start, int up, int down) {
    if (start + up - down < 0) return 0;
    long long all = B.choose(up + down, up);
    long long bad = B.choose(up + down, up + start + 1);  // reflected in height -1
    return (all - bad + MOD) % MOD;
}

long long catalan(const Binomial& B, int n) { return staysNonNegative(B, 0, n, n); }
