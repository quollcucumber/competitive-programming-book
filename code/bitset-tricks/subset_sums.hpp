#pragma once
#include <bits/stdc++.h>
using namespace std;

// Which sums 0..limit can be made from some of the numbers (each used at most once)?
// All numbers >= 0 and 0 <= limit < 2^20. The size N doubles until it is large enough.
template <int N = 64>
vector<char> subsetSums(const vector<int>& a, int limit) {
    if constexpr (N < (1 << 20))
        if (N <= limit) return subsetSums<2 * N>(a, limit);
    static bitset<N> can;  // static: a big bitset does not fit on every stack
    can.reset();
    can[0] = 1;
    for (int x : a) if (x < N) can |= can << x;
    vector<char> result(limit + 1);
    for (int s = 0; s <= limit; s++) result[s] = can[s];
    return result;
}
