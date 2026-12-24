#pragma once
#include <bits/stdc++.h>
using namespace std;

// coins[i] coins on step i, step 0 is the ground. A move takes at least one coin from a
// step i >= 1 and puts them on step i-1. Whoever cannot move loses.
// Returns {i, k}: moving k coins down from step i wins. {-1, 0} if the position is lost.
pair<int, long long> staircaseMove(const vector<long long>& coins) {
    int n = coins.size();
    long long x = 0;
    for (int i = 1; i < n; i += 2) x ^= coins[i];
    if (x == 0) return {-1, 0};
    for (int i = 1; i < n; i += 2)
        if ((coins[i] ^ x) < coins[i]) return {i, coins[i] - (coins[i] ^ x)};
    return {-1, 0};  // never reached
}
