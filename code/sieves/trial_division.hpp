#pragma once
#include <bits/stdc++.h>
using namespace std;

bool isPrimeSlow(long long n) {  // O(sqrt n), n <= 9e18 in range but slow past 1e14
    if (n < 2) return false;
    for (long long d = 2; d <= n / d; d++)
        if (n % d == 0) return false;
    return true;
}

// n >= 1. Pairs (prime, exponent) with increasing primes; empty for n == 1.
vector<pair<long long, int>> factorise(long long n) {
    vector<pair<long long, int>> result;
    for (long long d = 2; d <= n / d; d++) {
        if (n % d != 0) continue;
        int e = 0;
        while (n % d == 0) n /= d, e++;
        result.push_back({d, e});
    }
    if (n > 1) result.push_back({n, 1});  // the leftover has no divisor up to its root
    return result;
}
