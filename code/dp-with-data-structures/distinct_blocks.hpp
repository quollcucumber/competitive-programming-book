#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "range_add_max.hpp"

// Cut a into consecutive blocks. A block earns its number of different values minus fee.
// Largest total. Values of a must be in 0..n-1 (compress them first). O(n log n).
long long bestBlocks(const vector<int>& a, long long fee) {
    int n = a.size();
    RangeAddMax t(n + 1);                 // position j: f[j] + distinct(a[j..i-1]) - fee
    vector<int> last(n, -1);              // last position of each value so far
    long long f = 0;                      // f[i] = best total for the first i elements
    for (int i = 0; i < n; i++) {
        t.add(i, i + 1, f - fee);         // a block may now start at i
        t.add(last[a[i]] + 1, i + 1, 1);  // a[i] is new for exactly these starts
        last[a[i]] = i;
        f = t.query(0, i + 1);
    }
    return f;
}
