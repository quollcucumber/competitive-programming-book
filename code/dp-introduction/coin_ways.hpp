#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of ways to make target, modulo mod (mod >= 2). Coin values are positive
// and pairwise different.
// Ordered: 1+2 and 2+1 are two ways.
int orderedWays(const vector<int>& coins, int target, int mod) {
    vector<int> ways(target + 1, 0);
    ways[0] = 1;  // one way to make nothing: take no coins
    for (int s = 1; s <= target; s++)
        for (int c : coins)
            if (c <= s) ways[s] = (ways[s] + ways[s - c]) % mod;
    return ways[target];
}

// Unordered: 1+2 and 2+1 are the same way.
int unorderedWays(const vector<int>& coins, int target, int mod) {
    vector<int> ways(target + 1, 0);
    ways[0] = 1;
    for (int c : coins)
        for (int s = c; s <= target; s++) ways[s] = (ways[s] + ways[s - c]) % mod;
    return ways[target];
}
