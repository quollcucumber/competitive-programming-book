#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "combinatorics/binomial.hpp"

// Solutions of x[0] + ... + x[m-1] = total with 0 <= x[i] <= cap[i].
// O(2^m * m). Needs m >= 1 and a table up to total + m - 1.
long long boundedSolutions(const Binomial& B, int total, const vector<int>& cap) {
    int m = cap.size();
    long long answer = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        long long left = total;  // what remains after forcing x[i] > cap[i] for i in mask
        for (int i = 0; i < m; i++)
            if (mask >> i & 1) left -= cap[i] + 1LL;
        if (left < 0) continue;
        long long ways = B.choose(left + m - 1, m - 1);
        if (__builtin_popcount(mask) % 2) answer += MOD - ways;
        else answer += ways;
    }
    return answer % MOD;
}
