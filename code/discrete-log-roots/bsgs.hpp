#pragma once
#include <bits/stdc++.h>
using namespace std;

// Smallest x >= 0 with start * a^x = b (mod m), or -1. Needs gcd(a, m) = 1, m >= 1.
long long bsgs(long long a, long long b, long long m, long long start = 1) {
    a %= m; b %= m; start %= m;
    if (start == b) return 0;
    long long k = 1;
    while (k * k < m) k++;                    // k = ceil(sqrt(m))
    unordered_map<long long, long long> baby;
    baby.reserve(2 * k);
    long long v = b, step = 1 % m;
    for (long long j = 0; j < k; j++) {
        baby[v] = j;                          // b * a^j; the largest j wins
        v = (__int128)v * a % m;
        step = (__int128)step * a % m;        // ends as a^k
    }
    long long w = start;
    for (long long i = 1; i <= k; i++) {
        w = (__int128)w * step % m;           // start * a^(ik)
        auto it = baby.find(w);
        if (it != baby.end()) return i * k - it->second;
    }
    return -1;
}

// Smallest x >= 0 with a^x = b (mod m), or -1. Any a, b >= 0 and m >= 1.
long long discreteLog(long long a, long long b, long long m) {
    a %= m; b %= m;
    long long cur = 1 % m, used = 0;          // cur stands for a^used / (gcds removed)
    for (long long g; (g = __gcd(a, m)) > 1;) {
        if (cur == b) return used;
        if (b % g) return -1;
        b /= g; m /= g; used++;
        cur = (__int128)cur * (a / g) % m;
        a %= m;
    }
    long long x = bsgs(a, b, m, cur);
    return x < 0 ? -1 : x + used;
}
