#pragma once
#include <bits/stdc++.h>
using namespace std;

// p[s] = number of partitions of s, modulo mod, for all 0 <= s <= n.
// O(n sqrt n) time and O(n) memory.
vector<long long> partitionNumbers(int n, long long mod) {
    int B = sqrt((double)n);
    vector<long long> layer(n + 1, 0);
    layer[0] = 1 % mod;
    for (int part = 1; part <= B; part++)        // parts of size 1..B: a knapsack
        for (int s = part; s <= n; s++)
            layer[s] = (layer[s] + layer[s - part]) % mod;

    vector<long long> p = layer;                 // no big part at all
    for (int k = 1; k * (B + 1) <= n; k++) {     // exactly k parts, each at least B + 1
        vector<long long> next(n + 1, 0);
        for (int s = k * (B + 1); s <= n; s++)
            next[s] = (layer[s - (B + 1)] + next[s - k]) % mod;
        layer = next;
        for (int s = 0; s <= n; s++) p[s] = (p[s] + layer[s]) % mod;
    }
    return p;
}
