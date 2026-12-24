#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of non-empty subarrays whose sum is exactly target. Any signs. O(n log n).
long long subarraysWithSum(const vector<long long>& a, long long target) {
    map<long long, int> seen;                  // seen[v] = earlier prefix sums equal to v
    seen[0] = 1;                               // the empty prefix
    long long prefix = 0, total = 0;
    for (long long x : a) {
        prefix += x;                           // prefix sum at the right end r
        auto it = seen.find(prefix - target);  // the value needed at the left end l
        if (it != seen.end()) total += it->second;
        seen[prefix]++;                        // only now, so that l < r
    }
    return total;
}
