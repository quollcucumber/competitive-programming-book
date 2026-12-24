#pragma once
#include <bits/stdc++.h>
using namespace std;

// Subset sums when the numbers themselves have a small total.
// Needs w[i] >= 1. MAXS must be at least the sum of all w[i].
template <int MAXS>
bitset<MAXS + 1> subsetSumsSmallTotal(const vector<int>& w) {
    vector<int> cnt(MAXS + 1, 0);
    for (int x : w) cnt[x]++;
    bitset<MAXS + 1> can;
    can[0] = 1;
    for (int x = 1; x <= MAXS; x++) {
        if (cnt[x] > 2) {                 // keep 1 or 2, pair up the others
            int pairs = (cnt[x] - 1) / 2;
            cnt[x] -= 2 * pairs;
            cnt[2 * x] += pairs;          // 2x > x, so it is handled later
        }
        while (cnt[x]-- > 0) can |= can << x;
    }
    return can;
}
