#pragma once
#include <bits/stdc++.h>
using namespace std;

// How many of 1..limit are divisible by at least one number in d? All d[i] >= 1.
// signedUnion covers the non-empty choices made from d[i], d[i+1], ... on top of the
// numbers already chosen, whose least common multiple is lcmSoFar.
long long signedUnion(const vector<long long>& d, long long limit,
                      size_t i, long long lcmSoFar, int sign) {
    long long total = 0;
    for (; i < d.size(); i++) {
        long long step = d[i] / __gcd(lcmSoFar, d[i]);
        if (lcmSoFar > limit / step) continue;  // the lcm would exceed limit
        long long next = lcmSoFar * step;
        total += sign * (limit / next) + signedUnion(d, limit, i + 1, next, -sign);
    }
    return total;
}

long long countMultiples(const vector<long long>& d, long long limit) {
    return signedUnion(d, limit, 0, 1, 1);
}
