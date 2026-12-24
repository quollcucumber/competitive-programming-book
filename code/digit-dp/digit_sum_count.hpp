#pragma once
#include <bits/stdc++.h>
using namespace std;

// How many x with 0 <= x <= N have digit sum s? N >= 0, s >= 0.
struct DigitSumCount {
    string num;                       // digits of N, num[0] is the leading one
    vector<vector<long long>> memo;   // memo[i][left], only for tight = false

    long long f(int i, int left, bool tight) {
        if (left < 0) return 0;
        if (i == (int)num.size()) return left == 0;
        if (!tight && memo[i][left] != -1) return memo[i][left];
        int top = tight ? num[i] - '0' : 9;
        long long ways = 0;
        for (int d = 0; d <= top; d++)
            ways += f(i + 1, left - d, tight && d == top);
        if (!tight) memo[i][left] = ways;
        return ways;
    }

    long long count(long long N, int s) {
        num = to_string(N);
        memo.assign(num.size(), vector<long long>(s + 1, -1));
        return f(0, s, true);
    }
};
