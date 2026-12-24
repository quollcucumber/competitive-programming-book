#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fewest coins with total exactly s, or NO_WAY. All coin values must be positive.
struct CoinMemo {
    static constexpr int NO_WAY = 1e9, UNKNOWN = -1;
    vector<int> coins, memo;  // memo[s] = f(s) once it is known

    CoinMemo(const vector<int>& c, int maxSum) : coins(c), memo(maxSum + 1, UNKNOWN) {}

    int f(int s) {
        if (s == 0) return 0;
        if (memo[s] != UNKNOWN) return memo[s];  // solved before: look it up
        int best = NO_WAY;
        for (int c : coins)
            if (c <= s) best = min(best, f(s - c) + 1);  // the last coin is c
        return memo[s] = min(best, NO_WAY);              // keep NO_WAY + 1 out
    }
};
