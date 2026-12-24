#pragma once
#include <bits/stdc++.h>
using namespace std;

// Bit s of the result is 1 when some subset of w has sum exactly s, 0 <= s <= MAXS.
// Larger sums fall off the end of the bitset. Needs w[i] >= 0.
template <int MAXS>
bitset<MAXS + 1> subsetSums(const vector<int>& w) {
    bitset<MAXS + 1> can;
    can[0] = 1;  // the empty subset
    for (int x : w) can |= can << x;
    return can;
}
