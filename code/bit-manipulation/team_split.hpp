#pragma once
#include <bits/stdc++.h>
using namespace std;

// value[mask] is the value of the team made of the people in mask, for n people and
// 2^n masks. Splits all n people into teams and returns the largest total value. O(3^n).
long long bestSplit(int n, const vector<long long>& value) {
    vector<long long> best(1 << n, LLONG_MIN);
    best[0] = 0;
    for (int mask = 1; mask < 1 << n; mask++)
        for (int team = mask; team > 0; team = (team - 1) & mask)
            best[mask] = max(best[mask], value[team] + best[mask ^ team]);
    return best[(1 << n) - 1];
}
