#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "sieves/eratosthenes.hpp"

// isPrime[i] tells whether low + i is prime, for low <= low + i <= high.
// Needs 0 <= low <= high <= 1e14 or so, and memory for high - low + 1 bytes.
vector<char> segmentedSieve(long long low, long long high) {
    long long root = sqrtl((long double)high);
    while (root * root > high) root--;
    while ((root + 1) * (root + 1) <= high) root++;
    vector<char> isPrime(high - low + 1, 1);
    for (long long x = low; x <= min(high, 1LL); x++) isPrime[x - low] = 0;  // 0 and 1
    for (long long p : primesUpTo((int)root)) {
        // First multiple of p inside the range, but never before p * p.
        long long first = max(p * p, (low + p - 1) / p * p);
        for (long long j = first; j <= high; j += p) isPrime[j - low] = 0;
    }
    return isPrime;
}
