#pragma once
#include <bits/stdc++.h>
using namespace std;

// Splits an even number of values into two teams of equal size.
// Returns the smallest possible difference between the team sums.
long long equalTeams(const vector<long long>& a) {
    int n = a.size(), h = n / 2;  // each team also has h members
    // bySize[c]: values of "team 1 minus team 2" with c members in team 1
    auto signedSums = [&](int from, int to) {
        int m = to - from;
        vector<vector<long long>> bySize(m + 1);
        for (int mask = 0; mask < 1 << m; mask++) {
            long long s = 0;
            for (int i = 0; i < m; i++) s += (mask >> i & 1) ? a[from + i] : -a[from + i];
            bySize[__builtin_popcount(mask)].push_back(s);
        }
        for (auto& v : bySize) sort(v.begin(), v.end());
        return bySize;
    };
    auto L = signedSums(0, h), R = signedSums(h, n);
    long long best = LLONG_MAX;
    for (int c = 0; c <= h; c++) {
        auto& r = R[h - c];           // the right half supplies the other members
        for (long long x : L[c]) {    // want a partner as close to -x as possible
            auto it = lower_bound(r.begin(), r.end(), -x);
            if (it != r.end()) best = min(best, abs(x + *it));
            if (it != r.begin()) best = min(best, abs(x + *prev(it)));
        }
    }
    return best;
}
