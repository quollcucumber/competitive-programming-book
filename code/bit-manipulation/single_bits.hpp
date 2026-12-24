#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Bit 0 is the lowest bit. All functions need 0 <= i <= 62.
bool hasBit(ll x, int i) { return x >> i & 1; }
ll setBit(ll x, int i) { return x | 1LL << i; }     // make bit i a 1
ll clearBit(ll x, int i) { return x & ~(1LL << i); }  // make bit i a 0
ll flipBit(ll x, int i) { return x ^ 1LL << i; }

// The value of the lowest 1, for example 12 = 1100 gives 4 = 100. Gives 0 for x = 0.
ll lowestOne(ll x) { return x & -x; }
bool isPowerOfTwo(ll x) { return x > 0 && (x & (x - 1)) == 0; }

// The positions of all ones, from low to high. One round of the loop per 1. Needs x >= 0.
vector<int> onePositions(ll x) {
    vector<int> positions;
    for (; x > 0; x &= x - 1) positions.push_back(__builtin_ctzll(x));
    return positions;
}
