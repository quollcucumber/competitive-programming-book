#pragma once
#include <bits/stdc++.h>
using namespace std;

// How many x with 1 <= x <= N are written with exactly z zeros? N >= 0, z >= 0.
struct ZeroCount {
    string num;
    vector<array<vector<long long>, 2>> memo;  // memo[i][started][left]

    long long f(int i, int left, bool tight, bool started) {
        if (left < 0) return 0;
        if (i == (int)num.size()) return started && left == 0;
        long long& saved = memo[i][started][left];
        if (!tight && saved != -1) return saved;
        int top = tight ? num[i] - '0' : 9;
        long long ways = 0;
        for (int d = 0; d <= top; d++) {
            bool realZero = started && d == 0;
            ways += f(i + 1, left - realZero, tight && d == top, started || d > 0);
        }
        if (!tight) saved = ways;
        return ways;
    }

    long long count(long long N, int z) {
        num = to_string(N);
        vector<long long> unknown(z + 1, -1);
        memo.assign(num.size(), {unknown, unknown});
        return f(0, z, true, false);
    }
};
