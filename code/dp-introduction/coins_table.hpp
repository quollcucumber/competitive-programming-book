#pragma once
#include <bits/stdc++.h>
using namespace std;

// Returns a shortest list of coins with total exactly target.
// Second value is false if there is none. All coin values must be positive.
pair<vector<int>, bool> fewestCoins(const vector<int>& coins, int target) {
    const int NO_WAY = 1e9;
    vector<int> f(target + 1, NO_WAY), last(target + 1, -1);
    f[0] = 0;
    for (int s = 1; s <= target; s++)
        for (int c : coins)
            if (c <= s && f[s - c] + 1 < f[s]) {
                f[s] = f[s - c] + 1;
                last[s] = c;  // the choice that gave the best value
            }
    if (f[target] == NO_WAY) return {{}, false};
    vector<int> used;
    for (int s = target; s > 0; s -= last[s]) used.push_back(last[s]);
    return {used, true};
}
