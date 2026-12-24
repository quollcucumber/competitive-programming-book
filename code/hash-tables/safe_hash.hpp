#pragma once
#include <bits/stdc++.h>
using namespace std;

// Mixes all 64 input bits into all 64 output bits. The shift by a start-up value
// makes the function different in every run, so nobody can prepare bad keys for it.
struct SafeHash {
    static uint64_t mix(uint64_t x) {  // the "splitmix64" mixing function
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t secret =
            mix(chrono::steady_clock::now().time_since_epoch().count());
        return mix(x + secret);
    }
};
// Usage: unordered_map<long long, int, SafeHash> count;
